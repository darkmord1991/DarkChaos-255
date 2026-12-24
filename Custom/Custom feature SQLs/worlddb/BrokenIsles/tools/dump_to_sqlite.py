#!/usr/bin/env python3
"""Read a MySQL world dump (one or more .sql files in order, or a .tar.xz with one) into a local SQLite file.

    python -I dump_to_sqlite.py <out.sqlite> <dump.sql> [<dump2.sql> ...] [--member world] [--skip table,table]
                             [--only table,table]

The dump is only parsed, never executed: CREATE TABLE gives the column names, INSERT and REPLACE give the rows, every
other statement is ignored and counted. That keeps the big Legion and BfA sources off the live game host. Values keep
their type (integer, float, text, NULL). A table that is created twice keeps the last definition. Prints one line per
problem and the row count per table goes into the table `_rows`.
"""
import io
import re
import sqlite3
import sys
import tarfile
import time
from collections import Counter

VALUE = re.compile(
    r"""\s*(?:_binary\s*)?(?:'((?:[^'\\]|\\.|'')*)'|"((?:[^"\\]|\\.|"")*)"|(0x[0-9A-Fa-f]+)|(NULL)|([^,()'"\s][^,()'"]*))\s*([,)])""",
    re.S | re.I)
ESC = re.compile(r"\\(.)|''", re.S)
ESCMAP = {"n": "\n", "r": "\r", "t": "\t", "0": "\0", "Z": "\x1a", "b": "\b"}
HEAD = re.compile(r"(?:INSERT|REPLACE)\s+(?:IGNORE\s+)?INTO\s+`?(\w+)`?\s*(\([^)]*\))?\s*VALUES\s*", re.I)


def unescape(s):
    if "\\" not in s and "''" not in s:
        return s
    return ESC.sub(lambda m: "'" if m.group(1) is None else ESCMAP.get(m.group(1), m.group(1)), s)


def number(s):
    s = s.strip()
    try:
        v = int(s)
        return v if -(1 << 63) <= v < (1 << 63) else str(v)
    except ValueError:
        try:
            return float(s)
        except ValueError:
            return s


def statements(fh):
    """Whole statements that start with CREATE TABLE, INSERT or REPLACE; the first word of all others is counted."""
    buf, other = None, Counter()
    for line in fh:
        if buf is None:
            word = line[:14].upper()
            if word.startswith(("INSERT ", "REPLACE ", "CREATE TABLE ")):
                buf = [line]
            else:
                w = line.split(None, 1)
                if w and w[0][:1].isalpha():
                    other[w[0].upper()] += 1
                continue
        else:
            buf.append(line)
        if line.rstrip().endswith(";") and complete(buf):
            yield "".join(buf)
            buf = None
    if buf:
        yield "".join(buf)
    yield other


def complete(buf):
    """A ';' at the end of a line can stand inside a text: count the quotes that are not escaped."""
    if len(buf) == 1 and buf[0].startswith("CREATE"):
        return True
    if buf[0].startswith("CREATE"):
        return buf[-1].lstrip().startswith(")") or buf[-1].rstrip().endswith("*/;")     # the latter: a PARTITION list
    tail = buf[-1].rstrip()
    if not tail.endswith(");"):
        return False
    text = "".join(buf)
    text = re.sub(r"\\.", "", text, flags=re.S)
    return text.count("'") % 2 == 0


def rows_of(text, pos, bad):
    n = len(text)
    while pos < n:
        while pos < n and text[pos] in " \t\r\n,":
            pos += 1
        if pos >= n or text[pos] == ";":
            return
        if text[pos] != "(":
            bad.append(text[pos:pos + 60])
            return
        pos += 1
        row = []
        while True:
            m = VALUE.match(text, pos)
            if not m:
                bad.append(text[pos:pos + 60])
                return
            a, b, h, null, raw, end = m.groups()
            if a is not None:
                row.append(unescape(a))
            elif b is not None:
                row.append(unescape(b))
            elif h:
                row.append(int(h, 16) if len(h) <= 17 else h)
            elif null:
                row.append(None)
            else:
                row.append(number(raw))
            pos = m.end()
            if end == ")":
                break
        yield row


def open_dump(path, member):
    if path.endswith((".tar.xz", ".tar.gz", ".tar")):
        t = tarfile.open(path)
        names = [m for m in t.getmembers() if m.isfile() and member in m.name]
        for m in names:
            print("member", m.name, m.size // 1048576, "MB", flush=True)
            yield io.TextIOWrapper(t.extractfile(m), encoding="utf-8", errors="replace", newline="\n")
    else:
        yield open(path, encoding="utf-8", errors="replace", newline="\n")


def main():
    args = sys.argv[1:]
    member, skip = "world", set()
    if "--member" in args:
        i = args.index("--member")
        member = args[i + 1]
        del args[i:i + 2]
    if "--skip" in args:
        i = args.index("--skip")
        skip = set(args[i + 1].split(","))
        del args[i:i + 2]
    only = set()
    if "--only" in args:
        i = args.index("--only")
        only = set(args[i + 1].split(","))
        del args[i:i + 2]
    out, dumps = args[0], args[1:]
    db = sqlite3.connect(out)
    db.execute("PRAGMA journal_mode=OFF")
    db.execute("PRAGMA synchronous=OFF")
    cols, count, bad, other, t0 = {}, Counter(), [], Counter(), time.time()
    for path in dumps:
        for fh in open_dump(path, member):
            for st in statements(fh):
                if isinstance(st, Counter):
                    other += st
                    continue
                if st.startswith("CREATE"):
                    name = re.search(r"CREATE TABLE\s+(?:IF NOT EXISTS\s+)?`?(\w+)`?", st).group(1)
                    if name in skip or (only and name not in only):
                        continue
                    cs = re.findall(r"^\s*`(\w+)`\s+(\w+)", st, re.M)
                    seen, names = set(), []
                    for c, _t in cs:            # SQLite ignores the case of column names, MySQL dumps never clash
                        if c.lower() in seen:
                            raise SystemExit("%s: column %s twice" % (name, c))
                        seen.add(c.lower())
                        names.append(c)
                    cols[name] = names
                    db.execute('DROP TABLE IF EXISTS "%s"' % name)
                    db.execute('CREATE TABLE "%s" (%s)' % (name, ", ".join('"%s"' % c for c in names)))
                    pk = re.search(r"PRIMARY KEY\s*\(([^)]*)\)", st)
                    if pk:
                        key = re.findall(r"`(\w+)`", pk.group(1))
                        db.execute('CREATE INDEX "pk_%s" ON "%s" (%s)' % (name, name, ", ".join('"%s"' % k for k in key)))
                    continue
                m = HEAD.match(st)
                if not m:
                    bad.append("head: " + st[:80])
                    continue
                name = m.group(1)
                if name in skip or (only and name not in only):
                    continue
                if name not in cols:
                    bad.append("no CREATE TABLE for " + name)
                    continue
                names = re.findall(r"\w+", m.group(2)) if m.group(2) else cols[name]
                errs = []
                rows = list(rows_of(st, m.end(), errs))
                if errs:
                    bad.append("%s: %r" % (name, errs[0]))
                wrong = [r for r in rows if len(r) != len(names)]
                if wrong:
                    bad.append("%s: %d rows with %d instead of %d values" % (name, len(wrong), len(wrong[0]), len(names)))
                    rows = [r for r in rows if len(r) == len(names)]
                db.executemany('INSERT INTO "%s" (%s) VALUES (%s)' % (
                    name, ", ".join('"%s"' % c for c in names), ",".join("?" * len(names))), rows)
                count[name] += len(rows)
    db.execute("DROP TABLE IF EXISTS _rows")
    db.execute("CREATE TABLE _rows (name TEXT, n INTEGER)")
    db.executemany("INSERT INTO _rows VALUES (?, ?)", sorted((t, count.get(t, 0)) for t in cols))
    for sql in ("CREATE INDEX ix_c_map ON creature (map)", "CREATE INDEX ix_c_id ON creature (id)",
                "CREATE INDEX ix_g_map ON gameobject (map)", "CREATE INDEX ix_g_id ON gameobject (id)",
                "CREATE INDEX ix_ss ON smart_scripts (source_type, entryorguid)"):
        try:
            db.execute(sql)
        except sqlite3.OperationalError as err:
            print("index:", err)
    db.commit()
    print("%s: %d tables, %d rows, %d problems, %.0f s" % (out, len(cols), sum(count.values()), len(bad), time.time() - t0))
    for b in Counter(bad).most_common(25):
        print("  problem x%d: %s" % (b[1], b[0][:200]))
    print("  other statements:", dict(other.most_common(12)))


if __name__ == "__main__":
    main()
