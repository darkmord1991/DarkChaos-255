# -*- coding: utf-8 -*-
"""
DC thread safety ratchet.

Maps are updated at the same time, one thread each. A list that belongs to the
whole program (static, or at file level) can therefore be read by one map
thread while another one changes it, and that crashes the server once in a
while without any log line that explains it.

It enforces one rule over src/server/scripts/DC:

  DC-THREAD-1  A static or file-level container that is not const says why it
               is safe:

                   std::mutex sPicksLock;
                   std::unordered_map<uint32, Pick> sPicks; // thread-ok: guarded by sPicksLock

               The comment stands on the line of the declaration or directly
               above it. Usual reasons: "guarded by <lock>", "world thread
               only", "filled at startup, only read afterwards". Often there is
               a better way than a reason: state of one creature or one map
               belongs into its AI or into Map::CustomData, and work for the
               whole server into DarkChaos::MapThread::RunOnWorldThread.

This is a ratchet, not a sweep: the containers that existed when the rule came
are listed in codestyle-dc-threads-baseline.txt and are not reported. The list
may only get shorter. Containers inside a singleton class are not found; the
same rule holds for them.

Usage:  python apps/codestyle/codestyle-dc-threads.py
        python apps/codestyle/codestyle-dc-threads.py --write-baseline
Exit:   0 clean, 1 violations found.
"""

import collections
import os
import re
import sys

DC_ROOT = os.path.join("src", "server", "scripts", "DC")
BASELINE = os.path.join("apps", "codestyle", "codestyle-dc-threads-baseline.txt")

SOURCE_EXTENSIONS = (".cpp", ".h")

ALLOW_RE = re.compile(r"\bthread-ok:\s*\S")

CONTAINER = (r"std::(?:(?:unordered_)?(?:multi)?(?:map|set)|vector|deque|list|"
             r"forward_list|queue|priority_queue|stack|array)")

ALIAS_RE = re.compile(r"\busing\s+(\w+)\s*=\s*" + CONTAINER + r"\s*<")
TYPEDEF_RE = re.compile(r"\btypedef\s+" + CONTAINER + r"\s*<[^;]*>\s*(\w+)\s*;")

QUALIFIERS = r"(?P<quals>(?:(?:static|inline|extern|const|constexpr|constinit|thread_local)\s+)*)"
NAME_RE = re.compile(r"\s*(?P<const>const\b)?\s*(?P<name>[A-Za-z_]\w*)\s*(?P<next>[;={\[])")


def blank_comments_and_strings(code):
    """Same length and lines as code, with comments and literals blanked."""
    out = list(code)
    i, n = 0, len(code)

    def blank(start, end):
        for k in range(start, min(end, n)):
            if out[k] != "\n":
                out[k] = " "

    while i < n:
        two = code[i:i + 2]
        if two == "//":
            end = code.find("\n", i)
            end = n if end < 0 else end
        elif two == "/*":
            end = code.find("*/", i + 2)
            end = n if end < 0 else end + 2
        elif two == 'R"' and not (i and (code[i - 1].isalnum() or code[i - 1] == "_")):
            paren = code.find("(", i)
            close = ")" + code[i + 2:paren] + '"'
            end = code.find(close, paren)
            end = n if end < 0 else end + len(close)
        elif code[i] == '"' or (code[i] == "'" and not (i and code[i - 1].isalnum())):
            end = i + 1
            while end < n and code[end] != code[i] and code[end] != "\n":
                end += 2 if code[end] == "\\" else 1
            end += 1
        else:
            i += 1
            continue
        blank(i, end)
        i = end
    return "".join(out)


def file_level_spans(text):
    """For every position: 1 where only namespaces are open."""
    flags = bytearray(len(text) + 1)
    scopes = []
    others = 0
    start = 0  # of the statement the next brace belongs to
    for i, c in enumerate(text):
        flags[i] = others == 0
        if c == "{":
            is_namespace = bool(re.search(r"\bnamespace\b", text[start:i]))
            scopes.append(is_namespace)
            others += not is_namespace
            start = i + 1
        elif c == "}":
            if scopes and not scopes.pop():
                others -= 1
            start = i + 1
        elif c == ";":
            start = i + 1
    return flags


def after_template_arguments(text, index):
    """Index behind the '>' that closes the '<' at index."""
    depth = 0
    for i in range(index, len(text)):
        if text[i] == "<":
            depth += 1
        elif text[i] == ">" and text[i - 1] != "-":
            depth -= 1
            if depth == 0:
                return i + 1
        elif text[i] == ";":
            break
    return -1


def is_explained(raw_lines, first, last):
    """A reason on the lines of the declaration or in the comment above it."""
    if any(ALLOW_RE.search(line) for line in raw_lines[first:last + 1]):
        return True
    above = first - 1
    while above >= 0 and raw_lines[above].lstrip().startswith("//"):
        if ALLOW_RE.search(raw_lines[above]):
            return True
        above -= 1
    return False


def find_containers(raw):
    """(line number, name) of every container that needs a reason."""
    text = blank_comments_and_strings(raw)
    raw_lines = raw.split("\n")
    file_level = file_level_spans(text)

    aliases = ALIAS_RE.findall(text) + TYPEDEF_RE.findall(text)
    types = CONTAINER + r"\s*(?=<)"
    if aliases:
        types += r"|(?:" + "|".join(sorted(set(aliases))) + r")\b"
    declaration = re.compile(r"(?:^|[;{}])\s*" + QUALIFIERS + r"(?P<type>" + types + r")", re.M)

    found = []
    for match in declaration.finditer(text):
        quals = match.group("quals").split()
        if "const" in quals or "constexpr" in quals or "thread_local" in quals or "extern" in quals:
            continue

        begin = match.start("quals") if quals else match.start("type")
        if "static" not in quals and not file_level[begin]:
            continue

        end = match.end()
        if text[end:end + 1] == "<":
            end = after_template_arguments(text, end)
            if end < 0:
                continue

        name = NAME_RE.match(text, end)
        if not name or name.group("const"):
            continue

        first = text.count("\n", 0, begin)
        last = text.count("\n", 0, name.end("name"))
        if not is_explained(raw_lines, first, last):
            found.append((last + 1, name.group("name")))
    return found


def iter_sources(root):
    for base, _dirs, files in os.walk(root):
        for name in sorted(files):
            if name.endswith(SOURCE_EXTENSIONS):
                yield os.path.join(base, name)


def read_baseline():
    known = collections.Counter()
    if os.path.exists(BASELINE):
        with open(BASELINE, "r", encoding="utf-8") as handle:
            for line in handle:
                line = line.strip()
                if line and not line.startswith("#"):
                    path, name, count = line.rsplit(" ", 2)
                    known[(path, name)] = int(count)
    return known


def write_baseline(counts):
    with open(BASELINE, "w", encoding="utf-8", newline="\n") as handle:
        handle.write("# Containers that existed when codestyle-dc-threads.py came (file, name, number).\n")
        handle.write("# Lines may only be removed: after a fix, or after a thread-ok comment was written.\n")
        for (path, name), count in sorted(counts.items()):
            handle.write("{} {} {}\n".format(path, name, count))


def main():
    if not os.path.isdir(DC_ROOT):
        print("DC thread check: {} not found; run from the repository root.".format(DC_ROOT))
        return 0

    lines_of = collections.defaultdict(list)
    for path in iter_sources(DC_ROOT):
        with open(path, "r", encoding="utf-8", errors="ignore") as handle:
            raw = handle.read()
        key_path = os.path.relpath(path, DC_ROOT).replace(os.sep, "/")
        for line_no, name in find_containers(raw):
            lines_of[(key_path, name)].append(line_no)

    counts = collections.Counter({key: len(value) for key, value in lines_of.items()})
    if "--write-baseline" in sys.argv[1:]:
        write_baseline(counts)
        print("DC thread check : {} containers written to {}".format(sum(counts.values()), BASELINE))
        return 0

    known = read_baseline()
    new = sorted(key for key, count in counts.items() if count > known[key])
    if new:
        for path, name in new:
            print("DC-THREAD-1: {} at line {}: '{}' can be used by several map threads and has no reason why "
                  "that is safe".format(os.path.join(DC_ROOT, path),
                                        ", ".join(map(str, lines_of[(path, name)])), name))
        print("")
        print("DC thread safety check : Failed ({} violation(s))".format(len(new)))
        print("")
        print("Move the state into the AI or Map::CustomData, or say what protects it:  // thread-ok: <reason>")
        return 1

    gone = sum(count - counts[key] for key, count in known.items() if count > counts[key])
    if gone:
        print("DC thread safety check : Passed -- {} known container(s) are gone or explained. "
              "Shorten the list with --write-baseline.".format(gone))
        return 0

    print("DC thread safety check : Passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
