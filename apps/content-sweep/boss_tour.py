#!/usr/bin/env python3
"""Lets the harness fight every boss of the dc-boss-tour scenarios once. Runs on the server itself, no Claude session needed.

    boss_tour.py --check             says what stands in the way now and what it would do, starts nothing
    boss_tour.py --until 05:20       the tour; ends in time before 05:20, the next night goes on with the rest
    boss_tour.py --skip "Ra-den,Megaera"     the same without these bosses

It starts a scenario only while no real player is online and no stop, build, backup, measurement or other test runs, and
looks again before each one. Before each fight it writes the boss into tour.json. If the server crashes there, the tour of
this night ends and the boss goes into left_out.json, where it stays until somebody has looked and removes the line.
The file NO_TOUR in the data folder forbids the tour. The results are the reports of the harness, see sweep_report.py.
The scenarios come from apps/gameplay-test/gen_boss_scenarios.py.
"""
import json
import sys
import time
from pathlib import Path

import night_job
from night_job import SILENCE, ServerGone, ServerStopped, output, say

FIGHT_SECONDS = 82              # the way there, a pause, four health steps of 15 seconds and the loot


def without(scenario, labels):
    """The scenario without the fights of these bosses and without the way to them."""
    steps = [step for step in scenario["steps"]
             if not any(step.get("label") == label or step.get("label", "").startswith(f"{label}: ") for label in labels)]
    return {**scenario, "steps": steps}


def next_boss(steps, index):
    """The boss of the fight that runs at this step or comes after it."""
    return next((step["label"] for step in steps[index:] if step["action"] == "fight"), "")


def fights(scenario):
    return [step["label"] for step in scenario["steps"] if step["action"] == "fight"]


class Tour(night_job.Job):
    name, left_out_name = "tour", "left_out.json"

    def __init__(self, server, soap, runner, scenarios, target, until, skip=()):
        super().__init__(server, soap, runner, until)
        self.skip = set(skip)
        self.scenarios, self.target = Path(scenarios), Path(target)
        self.state = {"done": {}, "running": None, **self.state}

    def running(self, **fight):
        self.save(running=fight or None)

    # ------------------------------------------------------------------------------------------------------------------
    # Before a scenario
    # ------------------------------------------------------------------------------------------------------------------

    def own_obstacle(self):
        if output("pgrep", "-f", r"(run|gpt_soap_env)\.py .*(scenarios/|--suite)"):
            return "another session uses the harness"
        if '"active":true' in output("head", "-c", "200", str(self.server.root / "dc_testrun_live.json")):
            return "a dungeon test run is live"
        try:
            _, lines = self.soap.command(".dca test status")
        except self.runner.InfraError:
            return "the server does not answer"
        head = self.runner.parse_fields(" ".join(self.runner.gameplay_lines(lines)[:1]))
        if head.get("state") not in ("finished", "unknown"):
            return f"the harness is busy ({head.get('run_id')})"
        return ""

    def plan(self):
        """[(file name, scenario)] without the bosses that are left out, the longest untested first."""
        found, unknown = [], set(self.skip)
        for path in sorted(self.scenarios.glob("dc-boss-tour-*.json"), key=lambda p: (self.state["done"].get(p.name, 0), p.name)):
            labels = [entry["label"] for entry in self.left_out if entry["scenario"] == path.name]
            scenario = self.runner.load_scenario(path)
            unknown -= set(fights(scenario))
            scenario = without(scenario, [*labels, *self.skip])
            if fights(scenario):
                found.append((path.name, scenario))
        if unknown:
            raise SystemExit(f"--skip: no boss of this name: {', '.join(sorted(unknown))}")
        return found

    # ------------------------------------------------------------------------------------------------------------------
    # The fights
    # ------------------------------------------------------------------------------------------------------------------

    def after_crash(self, reason):
        last = self.state["running"]
        self.leave_out(last["label"], reason, scenario=last["scenario"])
        self.save(running=None, crash=time.time())

    def look_back(self):
        """A tour that died together with the server left its last fight behind."""
        last = self.state["running"]
        if last and last["pid"] != self.server.pid():
            self.after_crash("the server went down during the fight")
        elif last:
            self.running()

    def open_way(self, scenario, step):
        """Marks the raid bosses before this one as done, in the test character's own copy of the raid. Nobody else is there."""
        actor = scenario["actors"][0]["name"]
        for number in range(step["before"]):
            try:
                ok, lines = self.soap.command(f".instance setbossstate {number} 3 {actor}")
            except self.runner.InfraError as error:
                ok, lines = False, [str(error)]
            if not ok:
                say(f"  {step['label']}: number {number} could not be set: {' '.join(lines).strip()}")
                return

    def fight(self, name, scenario):
        """One scenario. Returns the result of the harness."""
        pid, steps = self.server.pid(), scenario["steps"]
        self.running(scenario=name, label=next_boss(steps, 0), at=time.time(), pid=pid)
        try:
            ok, lines = self.soap.command(f".dca test run {name}")
        except self.runner.InfraError as error:
            self.check_alive(pid)
            ok, lines = False, [str(error)]     # if it did start, the next look finds the harness busy and waits
        run_id = self.runner.parse_fields(" ".join(self.runner.gameplay_lines(lines))).get("run_id")
        if not ok or not run_id:
            self.running()
            return f"not started: {' '.join(lines)}"
        answer, end, current = time.time(), time.time() + scenario["timeout_ms"] / 1000 + 120, 0
        while True:
            time.sleep(1)
            self.check_alive(pid)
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
                if "before" in steps[step]:
                    self.open_way(scenario, steps[step])
                if label := next_boss(steps, step):
                    self.running(scenario=name, label=label, at=time.time(), pid=pid)
            if time.time() > end:
                self.soap.command(".dca test abort")
                self.running()
                return "took too long, aborted"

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
            except ServerStopped as stop:
                self.running()
                say(f"  {stop}, the tour ends, {len(plan) - number + 1} scenarios wait for the next night")
                return 0
            except ServerGone as error:
                self.after_crash(str(error))
                return 1
            finally:
                file.unlink(missing_ok=True)
        say(f"tour ended, {len(plan) - len(not_fought)} of {len(plan)} scenarios fought"
            + (f", NOT STARTED: {', '.join(not_fought)}" if not_fought else ""))
        return 0


def make(server, soap, runner, until, options):
    skip = [label.strip() for label in options.skip.split(",") if label.strip()]
    return Tour(server, soap, runner, Path(options.runner) / "scenarios", server.root / "gameplay-tests/scenarios", until, skip)


def check(tour):
    for name, scenario in tour.plan():
        print(f"{name}: {', '.join(fights(scenario))}")


if __name__ == "__main__":
    sys.exit(night_job.run(Tour, __doc__, make=make, check=check, arguments=[
        ("--skip", {"default": "", "help": "bosses to leave out this time, with commas between them"})]))
