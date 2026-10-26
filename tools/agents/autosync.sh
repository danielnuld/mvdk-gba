# run tools/autodraft.py --write in the build tree and bring the new src/auto files + data symbols into the repo
R=/mnt/d/mvdk-gba
cd /root/mvdk-gba-build
cp $R/tools/autodraft.py tools/
cp symbols.txt /tmp/sym.before
python3 tools/autodraft.py --write 2>&1 | tail -1
mkdir -p $R/src/auto
for f in src/auto/*.c; do b=$(basename $f .c); ls $R/src/*/$b.c >/dev/null 2>&1 || cp $f $R/src/auto/; done
diff /tmp/sym.before symbols.txt | grep '^> ' | cut -c3- | grep ' data$' > /tmp/newsym
python3 - <<'PY'
R = '/mnt/d/mvdk-gba/symbols.txt'
lines = open(R).read().rstrip('\n').split('\n')
have = {l.split()[0] for l in lines if l and not l.startswith('#')}
new = [l.strip() for l in open('/tmp/newsym') if l.strip() and l.split()[0] not in have]
head = [l for l in lines if l.startswith('#')]
body = sorted(set([l for l in lines if l and not l.startswith('#')] + new))
open(R, 'w', newline='\n').write('\n'.join(head + body) + '\n')
print(len(new), 'data symbols added')
PY
bash $R/tools/build.sh 2>&1 | grep -E 'mvdk.gba|rror'
cd $R && python3 tools/progress.py | head -1
