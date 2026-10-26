# move the AGB SDK flash functions that match at -O1 into src/flash/ (repo), then build
R=/mnt/d/mvdk-gba
cd /root/mvdk-gba-build
rsync -a --delete --exclude .git --exclude build $R/ ./ 2>/dev/null
mkdir -p src/flash $R/src/flash
cp -n $R/src/lib2/*.h src/flash/ 2>/dev/null; cp -n $R/src/lib2/*.h $R/src/flash/ 2>/dev/null
for f in sub_08074348 sub_08074464 sub_080744D8 sub_0807470C sub_080743DC sub_080745AC sub_08072C74; do
    [ -f src/nonmatching/$f.c ] || { echo "$f: no file"; continue; }
    cp src/nonmatching/$f.c src/flash/$f.c
    if python3 tools/check.py $f src/flash/$f.c | grep -q ': OK'; then
        git -C $R mv -f src/nonmatching/$f.c src/flash/$f.c 2>/dev/null || mv $R/src/nonmatching/$f.c $R/src/flash/$f.c
        echo "$f OK"
    else
        rm src/flash/$f.c; echo "$f still differs: $(python3 tools/check.py $f src/nonmatching/$f.c 2>&1 | head -2 | tail -1)"
    fi
done
bash $R/tools/build.sh 2>&1 | grep -E 'mvdk.gba|rror'
cd $R && python3 tools/progress.py | head -1
