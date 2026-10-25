#!/bin/sh
# Build in WSL on its own disk (the SD card is slow): sync the repo there, then make.
# usage (Windows): wsl.exe -e sh /mnt/d/mvdk-gba/tools/build.sh [make args]
set -e
[ -d /mnt/d/mvdk-gba ] || { mkdir -p /mnt/d && mount -t drvfs D: /mnt/d; }
W=/root/mvdk-gba-build
mkdir -p $W
rsync -a --delete --exclude .git --exclude build /mnt/d/mvdk-gba/ $W/
make -C $W "$@"
