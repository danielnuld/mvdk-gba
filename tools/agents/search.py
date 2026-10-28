"""Unattended code-free mutation search for a near-miss draft (no LLM).

usage (WSL, from a repo copy with baserom.gba): python3 tools/agents/search.py <func> <draft.c> <hours> [seed]

Random walk over code-free edits inside the function body: insert an empty
asm("" :: "r"(v)) / asm("" : "+r"(v)) / asm("" :: "g"(v)) / asm("") filler
after a statement, wrap a statement in do { } while (0), or undo an earlier
edit. A step is kept when the fulldiff count does not get worse (plateau
drift allowed). The best draft is written to scratch/search/<func>.best.c;
a 0-diff result is confirmed with check.py and written to <func>.match.c.
Every kept asm/do-while must still be reviewed by hand (asm uses of a
variable before its first set fake improvements).
"""
import os, random, re, subprocess, sys, time

func, src, hours = sys.argv[1], sys.argv[2], float(sys.argv[3])
random.seed(int(sys.argv[4]) if len(sys.argv) > 4 else None)
out = "scratch/search"
os.makedirs(out, exist_ok=True)
tmp = os.path.join(os.path.dirname(src), ".search_%s.c" % func)  # same dir: relative #includes work

lines = open(src).read().split("\n")
start = next(i for i, l in enumerate(lines) if re.match(r"^\w.*\b%s\(" % func, l))
end = next(i for i in range(start, len(lines)) if lines[i].startswith("}"))

TYPES = r"(?:const\s+)?(?:volatile\s+)?(?:unsigned\s+|signed\s+)?(?:u8|s8|u16|s16|u32|s32|int|long|short|char|struct\s+\w+|\w+_t)"
body = "\n".join(lines[start:end])
names = set(re.findall(TYPES + r"\s*\**\s*(\w+)\s*(?:=|;|,|\[|\))", body))
names -= {"void", "return", "if", "while", "for"}
names = sorted(n for n in names if not n.startswith("gUnk") and not n.startswith("sub_"))
SNIPS = ['asm("");'] + ['asm("" :: "r"(%s));' % n for n in names] + \
        ['asm("" : "+r"(%s));' % n for n in names] + ['asm("" :: "g"(%s));' % n for n in names]

def score(L):
    open(tmp, "w").write("\n".join(L))
    r = subprocess.run(["python3", "tools/fulldiff.py", func, tmp], capture_output=True, text=True, timeout=120)
    if "error" in r.stderr.lower() and not r.stdout.strip():
        return 10**6
    n = sum(1 for l in r.stdout.splitlines() if re.match(r"^[-+][a-z]", l))
    if n == 0:
        ok = subprocess.run(["python3", "tools/check.py", func, tmp], capture_output=True, text=True, timeout=120)
        return 0 if ": OK" in ok.stdout else 10**6
    return n

def stmt_lines(L, e):
    return [i for i in range(start + 1, e) if L[i].rstrip().endswith((";", "{")) and L[i].startswith("    ")]

def mutate(L):
    L = list(L)
    e = next(i for i in range(start, len(L)) if L[i].startswith("}"))
    added = [i for i in range(start + 1, e) if "/*s*/" in L[i]]
    r = random.random()
    if added and r < 0.25:                      # undo one of our edits
        i = random.choice(added)
        if "do {" in L[i]:
            L[i] = L[i].replace("do { ", "", 1).replace(" } while (0); /*s*/", "")
        else:
            del L[i]
        return L
    cand = stmt_lines(L, e)
    if not cand:
        return L
    i = random.choice(cand)
    ind = re.match(r"^\s*", L[i]).group(0)
    if r < 0.45 and L[i].rstrip().endswith(";") and "asm" not in L[i] and not L[i].strip().startswith(("return", "if", "for", "while", "do", "}", "case", "default", "break", "goto")) \
            and not re.match(r"\s*" + TYPES, L[i]):
        L[i] = ind + "do { " + L[i].strip() + " } while (0); /*s*/"   # wrap a plain statement
    else:
        nxt = L[i + 1] if i + 1 < len(L) else ""
        if re.match(r"\s*" + TYPES + r"\s", nxt):    # keep declarations first (C89)
            return L
        L.insert(i + 1, ind + random.choice(SNIPS) + " /*s*/")
    return L

cur = best = score(lines)
cur_L = best_L = lines
print("%s base %d, %d names" % (func, cur, len(names)), flush=True)
t_end = time.time() + hours * 3600
n = 0
while time.time() < t_end and best > 0:
    cand = mutate(cur_L)
    for _ in range(random.choice([0, 0, 1, 2])):  # occasionally several edits at once
        cand = mutate(cand)
    s = score(cand)
    n += 1
    if s <= cur:
        cur, cur_L = s, cand
        if s < best:
            best, best_L = s, cand
            open("%s/%s.best.c" % (out, func), "w").write("\n".join(best_L))
            print("%s eval %d: best %d" % (func, n, best), flush=True)
    if n % 200 == 0:                              # restart from best now and then
        cur, cur_L = best, best_L
        print("%s eval %d: cur %d best %d" % (func, n, cur, best), flush=True)
if best == 0:
    open("%s/%s.match.c" % (out, func), "w").write("\n".join(best_L))
    print("%s MATCH after %d evals" % (func, n), flush=True)
else:
    print("%s done: best %d after %d evals" % (func, best, n), flush=True)
os.remove(tmp)
