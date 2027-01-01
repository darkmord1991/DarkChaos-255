"""What the boss tour and the dungeon rotation share: when they may start something, and what happens after a crash."""
import argparse
import importlib.util
import json
import os
import re
import time
from pathlib import Path

from night_restart import Server, night_start, output, tail

HERE = Path(__file__).resolve().parent
SILENCE = 180                   # seconds without an answer until the server counts as hanging
RETRY = 60                      # seconds between two looks at an obstacle
PLAYERS = ("select count(*) from characters c join acore_logon.account a on a.id = c.account "
           "where c.online = 1 and a.username not like 'RNDBOT%' and c.name <> 'Dcdriver'")


class ServerGone(Exception):
    """The server crashed or hangs."""


class ServerStopped(Exception):
    """Somebody stopped the server on purpose."""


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


def moment(text, now):
    """The next time the clock shows HH:MM."""
    day = time.localtime(now)
    hour, minute = map(int, text.split(":"))
    at = time.mktime(day[:3] + (hour, minute, 0) + day[6:8] + (-1,))
    return at if at > now else at + 86400


def read(path, default):
    return json.loads(path.read_text(encoding="utf-8")) if path.exists() else default


def write(path, content):
    fresh = path.with_suffix(".new")
    fresh.write_text(json.dumps(content, ensure_ascii=False, indent=1), encoding="utf-8")
    fresh.replace(path)


class Job:
    """Keeps its state in <name>.json and what must not be started again until somebody has looked in <left_out>."""
    name, left_out_name = "", ""

    def __init__(self, server, soap, runner, until):
        self.server, self.soap, self.runner, self.until = server, soap, runner, until
        self.file, self.left_file = server.data / f"{self.name}.json", server.data / self.left_out_name
        self.state = {"crash": 0, **read(self.file, {})}
        self.left_out = read(self.left_file, [])

    def save(self, **changes):
        self.state.update(changes)
        write(self.file, self.state)

    def obstacle(self):
        """Why nothing may start now, or an empty text."""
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
        if (players := output("mysql", "-N", "acore_chars", "-e", PLAYERS).strip()) != "0":
            return f"{players or 'an unknown number of'} real player(s) online"
        return self.own_obstacle()

    def own_obstacle(self):
        return ""

    def wait_until_free(self, seconds):
        """False if nothing gets free early enough for something of this length."""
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

    def check_alive(self, pid):
        if self.server.pid() == pid:
            return
        if "Halting process..." in tail(self.server.log):
            raise ServerStopped("the server was stopped")
        raise ServerGone("the server crashed")

    def crashed_tonight(self):
        """After any crash of this night, also one that had nothing to do with this job: a second one leaves the server down."""
        restarts = read(self.server.data / "guard.json", {}).get("restarts", [])
        return max([self.state["crash"], *restarts]) >= night_start(time.time())

    def leave_out(self, label, reason, **more):
        self.left_out.append({"label": label, "at": time.time(), "reason": reason, **more})
        write(self.left_file, self.left_out)
        say(f"{reason} at {label}, which is left out until somebody looked ({self.left_file})")


def run(job_class, description, arguments=(), make=None, check=None):
    """The command line of a job. make(server, soap, runner, until, options) builds it, check(job) prints its plan."""
    home = Path.home()
    parser = argparse.ArgumentParser(description=description, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--until", default="05:20", help="HH:MM, nothing starts that would last longer (default 05:20)")
    parser.add_argument("--check", action="store_true", help="start nothing")
    parser.add_argument("--data", default=home / "content-sweep")
    parser.add_argument("--server", default=home / "azeroth-server")
    parser.add_argument("--home", default=home)
    parser.add_argument("--env", default=home / "ACMCP/.env", help="file with the SOAP account")
    parser.add_argument("--runner", default=HERE / "gameplay-test", help="folder with run.py and scenarios/")
    for name, settings in arguments:
        parser.add_argument(name, **settings)
    options = parser.parse_args()
    if not re.fullmatch(r"[0-2]\d:[0-5]\d", options.until):
        parser.error("--until HH:MM")
    options.process, options.session, options.tmux_socket = "worldserver", "ws", ""

    credentials(options.env)
    runner = load_runner(Path(options.runner) / "run.py")
    connection = argparse.Namespace(config=str(Path(options.server) / "etc/worldserver.conf"), host=None, port=None)
    server = Server(options)
    server.data.mkdir(parents=True, exist_ok=True)
    job = make(server, runner.Soap(connection), runner, moment(options.until, time.time()), options)
    if options.check:
        check(job)
        print("in the way now:", job.obstacle() or "nothing")
        return 0

    import fcntl
    with open(server.data / f"{job_class.name}.lock", "w", encoding="utf-8") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            say("it runs already")
            return 0
        return job.go()
