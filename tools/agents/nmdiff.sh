# diff size (changed lines) of every src/nonmatching file, smallest first
cd /root/mvdk-gba-build
rsync -a --delete --exclude .git --exclude build /mnt/d/mvdk-gba/ ./ 2>/dev/null
for f in src/nonmatching/sub_*.c; do
    n=$(basename $f .c)
    d=$(timeout 60 python3 tools/fulldiff.py $n $f 2>/dev/null | grep -c '^[-+][a-z]')
    echo "$d $n"
done | sort -n > /tmp/nmdiff.txt
cp /tmp/nmdiff.txt /mnt/d/mvdk-gba/tools/agents/nmdiff.txt
awk '{if($1==0)z++; else if($1<=10)a++; else if($1<=40)b++; else c++} END{print "0:",z," <=10:",a," <=40:",b," >40:",c}' /tmp/nmdiff.txt
