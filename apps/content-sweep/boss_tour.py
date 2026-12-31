#!/usr/bin/env python3
"""Lets the harness fight every boss of the dc-boss-tour scenarios once. Runs on the server itself, no Claude session needed.

    boss_tour.py --check             says what stands in the way now and what it would do, starts nothing
    boss_tour.py --until 05:20       the tour; ends in time before 05:20

It starts a scenario only while no real player is online and no stop, build, backup, measurement or other test runs, and
looks again before each one. Before each fight it writes the boss into tour.json. If the server crashes there, the tour of
this night ends and the boss goes into left_out.json, where it stays until somebody has looked and removes the line.
The file NO_TOUR in the data folder forbids the tour. The results are the reports of the harness, see sweep_report.py.
"""
import argparse
import importlib.util
import json
import os
import re
import sys
import time
from pathlib import Path

from night_restart import Server, night_start, output

HERE = Path(__file__).resolve().parent
FIGHT_SECONDS = 75              # four health steps of 15 seconds, the way there and the loot
SILENCE = 180                   # seconds without an answer until the server counts as hanging
RETRY = 60                      # seconds between two looks at an obstacle
PLAYERS = ("select count(*) from characters c join acore_logon.account a on a.id = c.account "
           "where c.online = 1 and a.username not like 'RNDBOT%' and c.name <> 'Dcdriver'")


class ServerGone(Exception):
    """The server crashed or hangs."""


def say(text):
    print(time.strftime("%Y-%m-%d %H:%M:%S"), text, flush=True)


def load_runner(path):
    spec = importlib.util.spec_from_file_location("gameplay_test_run", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def credentials(path):
    """The SOAP account for run.py, from the same file as gpt_soap_env.py. Never printed."""
    names = {"SOAP_USERNAME": "DC_SOAP_USER", "SOAP_PASSWORD": "DC_SOAP_PASSWORD"}
    for line in Path(path).read_text(encoding="utf-8", errors="surrogateescape").splitlines():
        key, sep, value = line.strip().partition("=")
        if sep and key in names:
            value = value.strip()
            quoted = len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'"
            os.environ[names[key]] = value[1:-1] if quoted else value


def without(scenario, labels):
    """The scenario without the fights of these bosses and without the way to them."""
    steps = [step for step in scenario["steps"] if not any(step.get("label") in (label, f"{label}: to the spot")
                                                           for label in labels)]
    return {**scenario, "steps": steps}


def next_boss(steps, index):
    """The boss of the fight that runs at this step or comes after it."""
    return next((step["label"] for step in steps[index:] if step["action"] == "fight"), "")


def fights(scenario):
    return [step["label"] for step in scenario["steps"] if step["action"] == "fight"]


class Tour:
    def __init__(self, server, soap, runner, scenarios, target, until):
        self.server, self.soap, self.runner, self.until = server, soap, runner, until
        self.scenarios, self.target = Path(scenarios), Path(target)
        self.file, self.left_file = server.data / "tour.json", server.data / "left_out.json"
        self.state = self.read(self.file, {"done": {}, "running": None, "crash": 0})
        self.left_out = self.read(self.left_file, [])

    @staticmethod
    def read(path, default):
        return json.loads(path.read_text(encoding="utf-8")) if path.exists() else default

    @staticmethod
    def write(path, content):
        fresh = path.with_suffix(".new")
        fresh.write_text(json.dumps(content, ensure_ascii=False, indent=1), encoding="utf-8")
        fresh.replace(path)

    def running(self, **fight):
        self.state["running"] = fight or None
        self.write(self.file, self.state)

    # ------------------------------------------------------------------------------------------------------------------
    # Before a scenario
    # ------------------------------------------------------------------------------------------------------------------

    def obstacle(self):
        """Why no fight may start now, or an empty text."""
        pid = self.server.pid()
        if not pid:
            return "no server runs"
        if int(output("ps", "-o", "etimes=", "-p", str(pid)).strip() or 0) < 600:
            return "the server started less than 10 minutes ago"
        if (self.server.data / "NO_TOUR").exists():
            return "the file NO_TOUR forbids it"
        if others := self.server.others():
            return f"a stop or build script is at work ({others[0]})"
        for name, text in (("mysqldump", "a backup"), ("perf", "a measurement")):
            if output("pgrep", "-x", name):
                return f"{text} runs"
        if output("pgrep", "-f", r"(run|gpt_soap_env)\.py .*(scenarios/|--suite)"):
            return "another session uses the harness"
        if '"active":true' in output("head", "-c", "200", str(self.server.root / "dc_testrun_live.json")):
            return "a dungeon test run is live"
        if (players := output("mysql", "-N", "acore_chars", "-e", PLAYERS).strip()) != "0":
            return f"{players or 'an unknown number of'} real player(s) online"
        try:
            _, lines = self.soap.command(".dca test status")
        except self.runner.InfraError:
            return "the server does not answer"
        head = self.runner.parse_fields(" ".join(self.runner.gameplay_lines(lines)[:1]))
        if head.get("state") not in ("finished", "unknown"):
            return f"the harness is busy ({head.get('run_id')})"
        return ""

    def wait_until_free(self, seconds):
        """False if nothing gets free early enough for a scenario of this length."""
        told = ""
        while time.time() + seconds < self.until:
            reason = self.obstacle()
            if not reason:
                return True
            if reason != told:
                say(f"waits: {reason}")
                told = reason
            time.sleep(RETRY)
        return False

    def plan(self):
        """[(file name, scenario)] without the bosses that are left out, the longest untested first."""
        found = []
        for path in sorted(self.scenarios.glob("dc-boss-tour-*.json"), key=lambda p: (self.state["done"].get(p.name, 0), p.name)):
            labels = [entry["label"] for entry in self.left_out if entry["scenario"] == path.name]
            scenario = without(self.runner.load_scenario(path), labels)
            if fights(scenario):
                found.append((path.name, scenario))
        return found

    # ------------------------------------------------------------------------------------------------------------------
    # The fights
    # ------------------------------------------------------------------------------------------------------------------

    def leave_out(self, scenario, label, reason):
        self.left_out.append({"scenario": scenario, "label": label, "at": time.time(), "reason": reason})
        self.write(self.left_file, self.left_out)
        self.state["crash"] = time.time()
        self.running()
        say(f"{reason} at {label}, the boss is left out until somebody looked ({self.left_file})")

    def look_back(self):
        """A tour that died together with the server left its last fight behind."""
        last = self.state["running"]
        if last and last["pid"] != self.server.pid():
            self.leave_out(last["scenario"], last["label"], "the server went down during the fight")
        elif last:
            self.running()

    def fight(self, name, scenario):
        """One scenario. Returns the result of the harness."""
        pid, steps = self.server.pid(), scenario["steps"]
        self.running(scenario=name, label=next_boss(steps, 0), at=time.time(), pid=pid)
        try:
            ok, lines = self.soap.command(f".dca test run {name}")
        except self.runner.InfraError as error:
            if self.server.pid() != pid:
                raise ServerGone("the server crashed") from None
            ok, lines = False, [str(error)]     # if it did start, the next look finds the harness busy and waits
        run_id = self.runner.parse_fields(" ".join(self.runner.gameplay_lines(lines))).get("run_id")
        if not ok or not run_id:
            self.running()
            return f"not started: {' '.join(lines)}"
        answer, end, current = time.time(), time.time() + scenario["timeout_ms"] / 1000 + 120, 0
        while True:
            time.sleep(1)
            if self.server.pid() != pid:
                raise ServerGone("the server crashed")
            try:
                _, lines = self.soap.command(f".dca test status {run_id}")
                answer = time.time()
            except self.runner.InfraError:
                if time.time() - answer > SILENCE:
                    raise ServerGone("the server did not answer any more") from None
                continue
            head = self.runner.parse_fields(" ".join(self.runner.gameplay_lines(lines)[:1]))
            if head.get("state") == "finished":
                self.state["done"][name] = time.time()
                self.running()
                return f"{head.get('result')}, {head.get('passed')} passed, {head.get('failed')} failed"
            step = int(head.get("step", "1/1").split("/")[0]) - 1
            if step > current:
                current = step
                if label := next_boss(steps, step):
                    self.running(scenario=name, label=label, at=time.time(), pid=pid)
            if time.time() > end:
                self.soap.command(".dca test abort")
                self.running()
                return "took too long, aborted"

    def crashed_tonight(self):
        """After any crash of this night, also one that had nothing to do with the tour: a second one leaves the server down."""
        restarts = self.read(self.server.data / "guard.json", {}).get("restarts", [])
        return max([self.state["crash"], *restarts]) >= night_start(time.time())

    def go(self):
        self.look_back()
        plan, not_fought = self.plan(), []
        say(f"{len(plan)} scenarios with {sum(len(fights(s)) for _, s in plan)} bosses, {len(self.left_out)} left out")
        for number, (name, scenario) in enumerate(plan, 1):
            if not self.wait_until_free(60 + FIGHT_SECONDS * len(fights(scenario))):
                say(f"no time left, {len(plan) - number + 1} scenarios wait for the next night")
                return 0
            if self.crashed_tonight():
                say("the server crashed this night, no fights before the next one")
                return 1
            file = self.target / name
            file.write_text(json.dumps(scenario, ensure_ascii=False), encoding="utf-8")
            say(f"{number}/{len(plan)} {name}: {', '.join(fights(scenario))}")
            try:
                result = self.fight(name, scenario)
                say(f"  {result}")
                if result.startswith("not started"):
                    not_fought.append(name)
            except ServerGone as error:
                last = self.state["running"]
                self.leave_out(last["scenario"], last["label"], str(error))
                return 1
            finally:
                file.unlink(missing_ok=True)
        say(f"tour ended, {len(plan) - len(not_fought)} of {len(plan)} scenarios fought"
            + (f", NOT STARTED: {', '.join(not_fought)}" if not_fought else ""))
        return 0


def moment(text, now):
    """The next time the clock shows HH:MM."""
    day = time.localtime(now)
    hour, minute = map(int, text.split(":"))
    at = time.mktime(day[:3] + (hour, minute, 0) + day[6:8] + (-1,))
    return at if at > now else at + 86400


def main(argv=None):
    home = Path.home()
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--until", default="05:20", help="HH:MM, no fight lasts longer (default 05:20)")
    parser.add_argument("--check", action="store_true", help="start nothing")
    parser.add_argument("--data", default=home / "content-sweep")
    parser.add_argument("--server", default=home / "azeroth-server")
    parser.add_argument("--home", default=home)
    parser.add_argument("--env", default=home / "ACMCP/.env", help="file with the SOAP account")
    parser.add_argument("--runner", default=HERE / "gameplay-test", help="folder with run.py and scenarios/")
    options = parser.parse_args(argv)
    if not re.fullmatch(r"[0-2]\d:[0-5]\d", options.until):
        parser.error("--until HH:MM")
    options.process, options.session, options.tmux_socket = "worldserver", "ws", ""

    credentials(options.env)
    runner = load_runner(Path(options.runner) / "run.py")
    connection = argparse.Namespace(config=str(Path(options.server) / "etc/worldserver.conf"), host=None, port=None)
    server = Server(options)
    server.data.mkdir(parents=True, exist_ok=True)
    tour = Tour(server, runner.Soap(connection), runner, Path(options.runner) / "scenarios",
                server.root / "gameplay-tests/scenarios", moment(options.until, time.time()))
    if options.check:
        for name, scenario in tour.plan():
            print(f"{name}: {', '.join(fights(scenario))}")
        print("in the way now:", tour.obstacle() or "nothing")
        return 0

    import fcntl
    with open(server.data / "tour.lock", "w", encoding="utf-8") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            say("a tour runs already")
            return 0
        return tour.go()


if __name__ == "__main__":
    sys.exit(main())
