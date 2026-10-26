# usage: merge2.sh N   merge.sh N, drop nonmatching copies of matched functions, build, progress
S=/mnt/d/mvdk-gba/tools/agents
bash $S/merge.sh "$1" 2>&1 | grep -E ' OK|symbols'
cd /mnt/d/mvdk-gba
for f in src/[!n]*/*.c; do rm -f "src/nonmatching/$(basename "$f")"; done
bash tools/build.sh 2>&1 | grep -E 'mvdk.gba|rror'
python3 tools/progress.py | grep -E "^(all|player|actions)"
ls src/nonmatching
