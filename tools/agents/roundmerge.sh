# merge a near-miss round: usage roundmerge.sh <list> (line k = agent k: func:group ...): matched files via merge2.sh, then each agent's own improved drafts
S=/mnt/d/mvdk-gba/tools/agents
R=/mnt/d/mvdk-gba
k=0
while read -r line; do
    k=$((k+1))
    for e in $line; do
        f=${e%%:*}
        [ -f /root/agent$k/src/nonmatching/$f.c ] && [ -f $R/src/nonmatching/$f.c ] && cp /root/agent$k/src/nonmatching/$f.c $R/src/nonmatching/
    done
    bash $S/merge2.sh $k 2>&1 | grep -E 'mvdk.gba|rror|^all'
done < ${1:-$S/round3.txt}
