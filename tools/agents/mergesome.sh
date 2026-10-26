# merge some agents of a near-miss round: usage mergesome.sh <list> N... (line N of the list = agent N's functions)
S=/mnt/d/mvdk-gba/tools/agents
R=/mnt/d/mvdk-gba
list=$1; shift
for k in "$@"; do
    for e in $(sed -n "${k}p" $list); do
        f=${e%%:*}
        [ -f /root/agent$k/src/nonmatching/$f.c ] && [ -f $R/src/nonmatching/$f.c ] && cp /root/agent$k/src/nonmatching/$f.c $R/src/nonmatching/
    done
    echo "agent$k"; bash $S/merge2.sh $k 2>&1 | grep -E 'mvdk.gba|rror|^all'
done
