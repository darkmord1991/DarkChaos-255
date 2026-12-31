#!/usr/bin/env python3
"""Starts the worldserver again after a crash at night, once per night. Cron calls it every minute, nobody has to be logged in:

    * 22,23,0-7 * * * /usr/bin/python3 /home/wowcore/content-sweep/bin/night_restart.py

It starts the server only if it saw it alive this night and the same process crashed. It leaves the server down after a
planned stop, while a stop or build script is at work (HOLD file, held lock, running compiler), after a second crash of
the same night, after a restart of the computer, and as long as the file NO_RESTART lies in the data folder.
What it did stands in restarts.jsonl, which the morning report prints. test_night_restart.py tests all of it.
"""
import argparse
import glob
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

NIGHT_BEGINS, NIGHT_ENDS = 22, 8                # hours
CRASH_SIGNALS = {4: "illegal instruction", 6: "abort", 7: "bus error", 8: "arithmetic error", 11: "memory access"}
KILLED = 137                                    # exit code of kill -9, which is also what the kernel does without memory
RECORD_WAIT = 300                               # seconds for the crash record to appear
DATA_WAIT = 600                                 # seconds for complete crash data and for the database
READY_WAIT = 300                                # seconds from the start to "World Initialized"
MIN_FREE_GB = 30
JEMALLOC = "/usr/lib/x86_64-linux-gnu/libjemalloc.so.2"


# ----------------------------------------------------------------------------------------------------------------------
# The decision
# ----------------------------------------------------------------------------------------------------------------------

def night_start(now):
    """The last 22:00."""
    day = time.localtime(now)
    begin = time.mktime(day[:3] + (NIGHT_BEGINS, 0, 0) + day[6:8] + (-1,))
    return begin if begin <= now else time.mktime(day[:2] + (day[2] - 1, NIGHT_BEGINS, 0, 0) + day[6:8] + (-1,))


def decide(state, facts, now):
    """No server runs. Returns (what, reason): "start", "wait" (ask again in a minute), "stay" (stays down, goes into the
    report) or "quiet" (stays down on purpose)."""
    waited = now - state["gone"]
    dump, code = facts["dump"], facts["exit_code"]
    if not state.get("pid") or state["gone"] - state["seen"] > 900:
        return "quiet", "it was down already when the watch of this night began"
    if facts["boot"] != state["boot"]:
        return "stay", "the computer was started anew"
    if facts["halted"]:
        if dump:
            return "stay", "it crashed at the end of a planned stop"
        return ("quiet", "planned stop") if code in (0, 2, None) else ("stay", f"it stopped by itself with code {code}")
    if facts["others"]:
        return "stay", f"a stop or build script is at work ({facts['others'][0]})"
    if dump:
        if dump["sig"] not in CRASH_SIGNALS:
            return "stay", f"somebody ended it with signal {dump['sig']}"
        if (facts["dump_busy"] or dump.get("corefile") != "present") and waited < DATA_WAIT:
            return "wait", "the crash data is still being written"
        cause = f"signal {dump['sig']}, {CRASH_SIGNALS[dump['sig']]}"
    else:
        if code is not None and code < 128:
            return "stay", f"it ended with code {code}, which is no crash"
        if waited < RECORD_WAIT:
            return "wait", "there is no crash record yet"
        if code == KILLED and facts["oom"] > state["oom"]:
            cause = "the computer had no memory left"
        elif code is not None and code - 128 in CRASH_SIGNALS:
            cause = f"signal {code - 128}, {CRASH_SIGNALS[code - 128]}, without crash data"
        else:
            return "stay", f"it ended without a crash record (code {code})"
    if any(at >= night_start(now) for at in state.get("restarts", [])):
        return "stay", f"second crash of this night ({cause})"
    if facts["switch"]:
        return "stay", f"the file NO_RESTART forbids it ({cause})"
    if facts["free_gb"] < MIN_FREE_GB:
        return "stay", f"only {facts['free_gb']} GB of disk are free ({cause})"
    if facts["pane"] not in ("bash", ""):
        return "stay", f"the window of the server is used by '{facts['pane']}' ({cause})"
    if not facts["mysql"]:
        return ("wait", "the database does not answer") if waited < DATA_WAIT else ("stay", f"no database ({cause})")
    return "start", cause


# ----------------------------------------------------------------------------------------------------------------------
# The facts
# ----------------------------------------------------------------------------------------------------------------------

def output(*command):
    try:
        return subprocess.run(command, capture_output=True, text=True, errors="replace", timeout=60, check=False).stdout
    except (OSError, subprocess.TimeoutExpired):
        return ""


def tail(path, size=65536):
    try:
        with open(path, "rb") as log:
            log.seek(max(0, os.path.getsize(path) - size))
            return log.read().decode("utf-8", "replace")
    except OSError:
        return ""


def held(files, locks):
    """The files that a running script has locked, by the text of /proc/locks. Never locks anything itself."""
    inodes = {line.split()[5].rsplit(":", 1)[1] for line in locks.splitlines() if " FLOCK " in line and "->" not in line}
    return [name for name in files if str(os.stat(name).st_ino) in inodes]


def last_exit_code(pane):
    """The code that the start line prints. Only at the end of the window, further up it belongs to an older run."""
    lines = [line for line in pane.splitlines() if line.strip()][-6:]
    codes = re.findall(r"^worldserver-exited-code=(\d+)", "\n".join(lines), re.M)
    return int(codes[-1]) if codes else None


class Server:
    def __init__(self, options):
        self.root, self.name, self.home = Path(options.server), options.process, Path(options.home)
        self.data, self.session = Path(options.data), options.session
        self.tmux = ["tmux"] + (["-L", options.tmux_socket] if options.tmux_socket else [])
        self.log = self.root / "logs" / "Server.log"

    def pid(self):
        pids = output("pgrep", "-x", self.name).split()
        return int(pids[0]) if pids else 0

    def pane(self, lines=200):
        return output(*self.tmux, "capture-pane", "-p", "-t", self.session, "-S", f"-{lines}")

    def dump(self, pid, after):
        text = output("coredumpctl", "list", "--json=short", "--no-pager", f"COREDUMP_PID={pid}").strip()
        dumps = [entry for entry in json.loads(text) if entry["time"] / 1e6 > after] if text.startswith("[") else []
        return dumps[-1] if dumps else None

    @staticmethod
    def boot():
        return Path("/proc/sys/kernel/random/boot_id").read_text().strip()

    @staticmethod
    def oom():
        return int(re.search(r"^oom_kill (\d+)", Path("/proc/vmstat").read_text(), re.M).group(1))

    def others(self):
        found = []
        for folder in ("stage-*", "merge*"):
            found += glob.glob(str(self.home / folder / "HOLD"))
            found += held(glob.glob(str(self.home / folder / "lock")), Path("/proc/locks").read_text())
        return found + [f"{name} runs" for name in ("ninja", "cc1plus") if output("pgrep", "-x", name)]

    def facts(self, state):
        return {
            "boot": self.boot(), "oom": self.oom(), "others": self.others(),
            "halted": "Halting process..." in tail(self.log),
            "exit_code": last_exit_code(self.pane()),
            "dump": self.dump(state["pid"], state["seen"] - 900) if state.get("pid") else None,
            # the kernel cuts names after 15 characters
            "dump_busy": bool(output("pgrep", "-x", "systemd-coredum")),
            "switch": (self.data / "NO_RESTART").exists(),
            "free_gb": shutil.disk_usage(self.home).free // 2 ** 30,
            "mysql": output("mysql", "-N", "-e", "select 1").strip() == "1",
            "pane": output(*self.tmux, "display-message", "-p", "-t", self.session, "#{pane_current_command}").strip(),
        }

    # ------------------------------------------------------------------------------------------------------------------
    # The start
    # ------------------------------------------------------------------------------------------------------------------

    def keep_evidence(self, state, dump, now):
        """The last lines of the logs and the stack of the crash. The crash data itself stays with systemd."""
        folder = self.data / "crash" / time.strftime("%Y-%m-%d_%H%M", time.localtime(dump["time"] / 1e6 if dump else now))
        folder.mkdir(parents=True, exist_ok=True)
        for name in ("Server.log", "Errors.log", "dcsystem.log", "DungeonClear.log"):
            (folder / name).write_text(tail(self.root / "logs" / name), encoding="utf-8")
        (folder / "console.txt").write_text(self.pane(), encoding="utf-8")
        stack = output("coredumpctl", "info", "--no-pager", str(state["pid"])) if dump else ""
        (folder / "stack.txt").write_text(stack, encoding="utf-8")
        for path in re.findall(r"^\s*Storage: (\S+)", stack, re.M):
            try:                                # the file cache keeps the 7 GB otherwise, and the server needs large pages
                handle = os.open(path, os.O_RDONLY)
                os.posix_fadvise(handle, 0, 0, os.POSIX_FADV_DONTNEED)
                os.close(handle)
            except OSError:
                pass
        if "Failed to reconnect to the MySQL server" in tail(self.root / "logs" / "Errors.log"):
            return folder, ", it lost the database"
        log = tail(self.log)
        if "World Thread hangs for" in log:
            maps = re.findall(r"still updates map (\S+)", log)
            return folder, f", it hung on map {maps[-1]} and the freeze watch ended it" if maps else ", it hung"
        return folder, ""

    def type_line(self, text):
        subprocess.run([*self.tmux, "send-keys", "-t", self.session, text, "Enter"], check=True, timeout=30)

    def start(self):
        """The same start line as by hand. Returns the pid once the world is ready, 0 if it did not come up."""
        if not output(*self.tmux, "list-panes", "-t", self.session):
            subprocess.run([*self.tmux, "new-session", "-d", "-s", self.session, "-c", str(self.root)], check=True, timeout=30)
            time.sleep(1)
        begin = time.strftime("%Y-%m-%d %H:%M:%S")
        preload = f"export LD_PRELOAD={JEMALLOC}; " if os.path.exists(JEMALLOC) else ""
        self.type_line(f"{preload}cd {self.root} && ulimit -n 65536; ./bin/{self.name}; "
                       "echo worldserver-exited-code=$? $(TZ=Europe/Berlin date +%FT%T%Z)")
        end = time.time() + READY_WAIT
        while time.time() < end:
            time.sleep(1)
            if any("World Initialized" in line and line[:19] >= begin for line in tail(self.log).splitlines()):
                return self.pid()
        return 0

    def after_start(self):
        """Copies of map 750 open by themselves since DC.Layers.Auto = 1. Without it they need the command."""
        settings = tail(self.root / "etc" / "worldserver.conf", 2 ** 24)
        if not re.search(r"^DC\.Layers\.Auto\s*=\s*1", settings, re.M):
            self.type_line("dca layer open 750")


# ----------------------------------------------------------------------------------------------------------------------

def save(path, state):
    fresh = path.with_suffix(".new")
    fresh.write_text(json.dumps(state), encoding="utf-8")
    fresh.replace(path)


def watch(server, now, dry=False):
    """One look, called every minute."""
    path = server.data / "guard.json"
    state = json.loads(path.read_text(encoding="utf-8")) if path.exists() else {}
    clock = lambda at: time.strftime("%H:%M:%S", time.localtime(at))
    pid = server.pid()
    if pid:
        state.update(pid=pid, seen=now, boot=server.boot(), oom=server.oom(), gone=None, down=None)
        save(path, state)
        return f"pid {pid} runs"
    if state.get("down"):
        return f"down: {state['down']}"
    state["gone"] = state.get("gone") or now
    facts = server.facts(state)
    what, reason = decide(state, facts, now)
    if what == "start" and server.pid():
        return "somebody else has just started it"
    if dry:
        return f"would {what}: {reason}"
    if what != "wait":
        state["down"] = reason
    if what == "start":                         # counted before the start, so that no error here can start it twice
        state["restarts"] = [at for at in state.get("restarts", []) if at > now - 30 * 86400] + [now]
    save(path, state)
    if what in ("wait", "quiet"):
        return f"{what}: {reason}"

    at = facts["dump"]["time"] / 1e6 if facts["dump"] else state["gone"]
    try:
        folder, detail = server.keep_evidence(state, facts["dump"], now)
    except OSError as error:                    # no reason to leave the server down
        folder, detail = f"nothing, the logs could not be kept: {error}", ""
    if what == "stay":
        text = f"the server is DOWN since {clock(at)} and was not started: {reason}{detail}"
    else:
        pid = server.start()
        ready = time.time()
        if pid:
            server.after_start()
            state.update(pid=pid, seen=ready, gone=None, down=None)
            save(path, state)
            text = (f"crash at {clock(at)} ({reason}{detail}), started again, ready at {clock(ready)}, down for "
                    f"{int(ready - at) // 60} min {int(ready - at) % 60} s")
        else:
            text = f"crash at {clock(at)} ({reason}{detail}), the new start was NOT ready after {READY_WAIT} s"
    with open(server.data / "restarts.jsonl", "a", encoding="utf-8") as events:
        events.write(json.dumps({"t": at, "text": f"{text}; see {folder}"}) + "\n")
    return text


def main(argv=None):
    import fcntl                                # not on Windows, where only the unit tests run

    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    home = Path.home()
    parser.add_argument("--data", default=home / "content-sweep")
    parser.add_argument("--server", default=home / "azeroth-server")
    parser.add_argument("--home", default=home, help="folder with the stage-* and merge* folders")
    parser.add_argument("--process", default="worldserver")
    parser.add_argument("--session", default="ws")
    parser.add_argument("--tmux-socket", default="", help="for the test: another tmux server")
    parser.add_argument("--any-hour", action="store_true", help="for the test: also by day")
    parser.add_argument("--dry", action="store_true", help="only say what it would do")
    options = parser.parse_args(argv)
    now = time.time()
    if not options.any_hour and NIGHT_ENDS <= time.localtime(now).tm_hour < NIGHT_BEGINS:
        return 0
    server = Server(options)
    server.data.mkdir(parents=True, exist_ok=True)
    with open(server.data / "guard.lock", "w", encoding="utf-8") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            return 0                            # the look of the last minute is still starting the server
        text = watch(server, now, options.dry)
    if sys.stdout.isatty() or not re.match(r"pid|down", text):     # the log of the cron job gets no line for a quiet minute
        print(time.strftime("%Y-%m-%d %H:%M:%S"), text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
