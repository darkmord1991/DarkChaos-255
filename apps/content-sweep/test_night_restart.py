#!/usr/bin/env python3
"""Tests of night_restart.py. The first class needs nothing. The second one starts, stops and crashes a stand-in process in
its own tmux server and runs only where tmux and coredumpctl are (it never touches a process called worldserver):

    python3 apps/content-sweep/test_night_restart.py
"""
import contextlib
import io
import json
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

import night_restart as guard

NIGHT = time.mktime(time.strptime("2026-12-31 04:47:41", "%Y-%m-%d %H:%M:%S"))


class Decision(unittest.TestCase):
    STATE = {"pid": 77, "seen": NIGHT - 41, "gone": NIGHT, "boot": "a", "oom": 0, "restarts": []}
    FACTS = {"boot": "a", "oom": 0, "others": [], "halted": False, "exit_code": 139, "dump": {"sig": 11, "corefile": "present"},
             "dump_busy": False, "switch": False, "free_gb": 400, "mysql": True, "pane": "bash"}

    def check(self, what, words="", after=0, state=None, **facts):
        answer = guard.decide({**self.STATE, **(state or {})}, {**self.FACTS, **facts}, NIGHT + after)
        self.assertEqual(answer[0], what, answer)
        self.assertIn(words, answer[1])

    def test_a_crash_starts_it(self):
        self.check("start", "signal 11")

    def test_a_planned_stop_does_not(self):
        self.check("quiet", "planned stop", halted=True, dump=None, exit_code=0)
        self.check("quiet", "planned stop", halted=True, dump=None, exit_code=None)
        self.check("stay", "end of a planned stop", halted=True)
        self.check("stay", "by itself with code 1", halted=True, dump=None, exit_code=1)

    def test_a_stop_script_at_work_does_not(self):
        self.check("stay", "HOLD", others=["/home/wowcore/stage-next65/HOLD"])

    def test_only_the_first_crash_of_a_night(self):
        self.check("stay", "second crash", state={"restarts": [NIGHT - 3 * 3600]})
        self.check("start", state={"restarts": [NIGHT - 8 * 3600]})             # 20:47, before this night

    def test_a_kill_by_hand_does_not(self):
        self.check("wait", dump=None, exit_code=137)
        self.check("stay", "without a crash record", after=301, dump=None, exit_code=137)
        self.check("stay", "signal 3", dump={"sig": 3, "corefile": "present"})
        self.check("stay", "is no crash", dump=None, exit_code=1)

    def test_no_memory_and_a_lost_record_are_crashes(self):
        self.check("start", "no memory left", after=301, dump=None, exit_code=137, oom=1)
        self.check("start", "without crash data", after=301, dump=None, exit_code=139)

    def test_it_waits_for_the_crash_data_and_the_database(self):
        self.check("wait", "being written", dump_busy=True)
        self.check("wait", "being written", dump={"sig": 11, "corefile": "missing"})
        self.check("start", after=601, dump={"sig": 11, "corefile": "missing"})
        self.check("wait", "database", mysql=False)
        self.check("stay", "no database", after=601, mysql=False)

    def test_other_reasons_to_stay_down(self):
        self.check("stay", "started anew", boot="b")
        self.check("stay", "NO_RESTART", switch=True)
        self.check("stay", "GB of disk", free_gb=12)
        self.check("stay", "used by 'gdb'", pane="gdb")
        self.check("quiet", "down already", state={"seen": NIGHT - 7200})
        self.check("quiet", "down already", state={"pid": None})

    def test_the_night_begins_at_22(self):
        for now, begin in (("2026-12-31 22:00:00", "2026-12-31 22:00:00"), ("2027-01-01 07:59:59", "2026-12-31 22:00:00"),
                           ("2026-12-31 21:59:59", "2026-12-30 22:00:00")):
            at = guard.night_start(time.mktime(time.strptime(now, "%Y-%m-%d %H:%M:%S")))
            self.assertEqual(time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(at)), begin)

    def test_the_exit_code_of_an_older_run_does_not_count(self):
        old = "worldserver-exited-code=139 2026-12-31T04:48:49CET\n"
        self.assertEqual(guard.last_exit_code(old + "$ "), 139)
        self.assertIsNone(guard.last_exit_code(old + "some line\n" * 20))

    def test_locks_are_read_not_taken(self):
        with tempfile.TemporaryDirectory() as folder:
            free, busy = Path(folder, "free"), Path(folder, "busy")
            free.touch(), busy.touch()
            locks = f"1: POSIX  ADVISORY  WRITE 9 fc:00:{free.stat().st_ino} 0 EOF\n" \
                    f"2: FLOCK  ADVISORY  WRITE 9 fc:00:{busy.stat().st_ino} 0 EOF\n"
            self.assertEqual(guard.held([str(free), str(busy)], locks), [str(busy)])


STAND_IN = r"""#!/bin/bash
cd "$(dirname "$0")/.."
[ -e logs/Server.log ] && mv logs/Server.log "logs/Server.log.$(date +%s%N)"
echo "$(date '+%F %T') INFO WORLD: World Initialized In 0 Minutes 1 Seconds" > logs/Server.log
while read -r line; do
  echo "$line" >> logs/typed.txt
  case "$line" in "server shutdown"*) echo "$(date '+%F %T') INFO Halting process..." >> logs/Server.log; exit 0;; esac
done
"""


@unittest.skipUnless(shutil.which("tmux") and shutil.which("coredumpctl"), "needs tmux and coredumpctl")
class StandIn(unittest.TestCase):
    NAME = "wstandin"

    @classmethod
    def setUpClass(cls):
        # systemd keeps 4 GiB of crash data at most: any new crash, also this one, makes it delete the data of the server
        large = [path.name for path in Path("/var/lib/systemd/coredump").glob("core.*") if path.stat().st_size > 10 ** 8]
        if large:
            raise unittest.SkipTest(f"a crash here would make the system delete the crash data {large}")

    def setUp(self):
        limit = guard.MIN_FREE_GB
        self.addCleanup(setattr, guard, "MIN_FREE_GB", limit)
        guard.MIN_FREE_GB = 0                                                   # the test folder may lie in memory
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.home = Path(folder.name)
        for name in ("server/bin", "server/logs", "server/etc", "data", "stage-x"):
            (self.home / name).mkdir(parents=True)
        program = self.home / "server/bin" / self.NAME
        program.write_text(STAND_IN)
        program.chmod(0o755)
        (self.home / "server/etc/worldserver.conf").write_text("DC.Layers.Auto = 0\n")
        self.socket = f"guardtest{os.getpid()}"
        self.addCleanup(subprocess.run, ["tmux", "-L", self.socket, "kill-server"], capture_output=True, check=False)
        self.options = ["--home", str(self.home), "--server", str(self.home / "server"), "--data", str(self.home / "data"),
                        "--process", self.NAME, "--tmux-socket", self.socket, "--any-hour"]
        subprocess.run(["tmux", "-L", self.socket, "new-session", "-d", "-s", "ws"], check=True)
        self.type_line(f"cd {self.home}/server; ./bin/{self.NAME}; echo worldserver-exited-code=$?")
        self.first = self.wait_for(self.pid)
        self.look()

    def type_line(self, text):
        subprocess.run(["tmux", "-L", self.socket, "send-keys", "-t", "ws", text, "Enter"], check=True)

    def pid(self):
        return int((guard.output("pgrep", "-x", self.NAME).split() or [0])[0])

    def wait_for(self, question, seconds=20):
        end = time.time() + seconds
        while not (answer := question()):
            self.assertLess(time.time(), end, "nothing happened")
            time.sleep(0.2)
        return answer

    def look(self):
        """What cron does once a minute; here every second, as long as the answer is wait."""
        while True:
            with contextlib.redirect_stdout(io.StringIO()) as out:
                guard.main(self.options)
            if "wait:" not in out.getvalue():
                return out.getvalue()
            time.sleep(1)

    def crash(self):
        os.kill(self.pid(), signal.SIGSEGV)
        self.wait_for(lambda: not self.pid())

    def events(self):
        path = self.home / "data/restarts.jsonl"
        return [json.loads(line)["text"] for line in path.read_text().splitlines()] if path.exists() else []

    def test_first_crash_starts_second_does_not(self):
        self.crash()
        self.assertIn("started again", self.look())
        second = self.pid()
        self.assertNotIn(second, (0, self.first))
        self.wait_for(lambda: "dca layer open 750" in (self.home / "server/logs/typed.txt").read_text())
        self.look()
        self.crash()
        self.assertIn("second crash of this night", self.look())
        for _ in range(3):
            self.look()
        self.assertEqual(self.pid(), 0)
        self.assertEqual(len(self.events()), 2)
        folder = next((self.home / "data/crash").iterdir())
        self.assertIn("World Initialized", (folder / "Server.log").read_text())
        self.assertIn("PID: ", (folder / "stack.txt").read_text())

    def test_planned_stop(self):
        self.type_line("server shutdown 10")
        self.wait_for(lambda: not self.pid())
        for _ in range(3):
            self.look()
        self.assertEqual((self.pid(), self.events()), (0, []))

    def test_crash_while_a_stop_script_works(self):
        (self.home / "stage-x/HOLD").touch()
        self.crash()
        self.look()
        (self.home / "stage-x/HOLD").unlink()                                   # the script ends, the decision stays
        self.look()
        self.assertEqual(self.pid(), 0)
        self.assertIn("a stop or build script is at work", self.events()[0])

    def test_crash_while_a_script_holds_its_lock(self):
        holder = subprocess.Popen(["flock", str(self.home / "stage-x/lock"), "sleep", "60"])
        self.addCleanup(holder.wait)
        self.addCleanup(subprocess.run, ["pkill", "-P", str(holder.pid)], check=False)
        self.wait_for((self.home / "stage-x/lock").exists)
        time.sleep(0.5)
        self.crash()
        self.look()
        self.assertEqual(self.pid(), 0)
        self.assertIn("stage-x/lock", self.events()[0])

    def test_somebody_starts_it_by_hand(self):
        self.crash()
        self.type_line(f"./bin/{self.NAME}")
        by_hand = self.wait_for(self.pid)
        self.look()
        self.assertEqual((self.pid(), self.events()), (by_hand, []))


if __name__ == "__main__":
    print("python", sys.version.split()[0])
    unittest.main()
