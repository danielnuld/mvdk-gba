# bring the agents' work into the repo: their matching src/player/*.c, src/nonmatching/*.c, new data symbols
R=/mnt/d/mvdk-gba
for k in "$@"; do
    A=/root/agent$k
    for f in $A/src/[!n]*/*.c; do
        [ -f "$f" ] || continue
        fn=$(basename "$f" .c); d=$(basename $(dirname "$f"))
        [ "$d" = auto ] && continue
        # the repo copy wins, except over tools/autodraft.py's output (src/auto), which a hand-written C replaces
        ls $R/src/*/$fn.c 2>/dev/null | grep -qvE '/(auto|nonmatching)/' && continue
        if (cd $A && python3 tools/check.py "$fn" "src/$d/$fn.c" | grep -q ': OK'); then mkdir -p $R/src/$d; cp "$f" $R/src/$d/; rm -f $R/src/auto/$fn.c; echo "agent$k $fn OK"; else echo "agent$k $fn not matching (left out)"; fi
    done
    for f in $A/src/nonmatching/*.c; do [ -f "$f" ] && [ ! -f $R/src/nonmatching/$(basename $f) ] && cp "$f" $R/src/nonmatching/ && echo "agent$k $(basename $f) nonmatching"; done
    for h in $A/src/[!n]*/*.h; do d=$(basename $(dirname $h)); [ -f $R/src/$d/$(basename $h) ] || { mkdir -p $R/src/$d; cp $h $R/src/$d/; echo "agent$k new header $d/$(basename $h)"; }; done
    for h in $A/include/*.h; do [ -f $R/include/$(basename $h) ] || { cp $h $R/include/; echo "agent$k new header $(basename $h)"; }; done
    tr -d '' < $A/symbols.txt | grep ' data$' >> /tmp/newdata.txt
done
python3 - <<'PY'
import os
R = '/mnt/d/mvdk-gba/symbols.txt'
lines = open(R).read().rstrip('\n').split('\n')
have = {l.split()[0] for l in lines if l and not l.startswith('#')}
new = [l.strip() for l in open('/tmp/newdata.txt') if l.strip() and l.split()[0] not in have]
new = sorted(set(new))
head = [l for l in lines if l.startswith('#')]
body = sorted(set([l for l in lines if l and not l.startswith('#')] + new))
open(R, 'w', newline='\n').write('\n'.join(head + body) + '\n')
print(len(new), 'data symbols added')
os.remove('/tmp/newdata.txt')
PY
