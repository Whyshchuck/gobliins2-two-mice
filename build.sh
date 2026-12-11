#!/bin/bash
# Builds the patched ScummVM and the starter, and puts the package together
# in out/gobliins2-two-mice. Run from an MSYS2 MinGW 64-bit shell, with the
# gob2-two-mice branch of the patched ScummVM cloned into ./scummvm.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="$HERE/out/gobliins2-two-mice"

mkdir -p "$HERE/scummvm/build"
cd "$HERE/scummvm/build"
[ -f config.mk ] || ../configure --disable-all-engines --enable-engine=gob --enable-release
make -j"$(nproc)"

rm -rf "$OUT"
mkdir -p "$OUT/program" "$OUT/game"
gcc -O2 -municode -mwindows "$HERE/starter/starter.c" -o "$OUT/Gobliins 2 - 2 players.exe"
cp scummvm.exe "$OUT/program/"
strip "$OUT/program/scummvm.exe"
for dll in $(ldd scummvm.exe | grep -i mingw64 | awk '{print $3}'); do cp "$dll" "$OUT/program/"; done
cp ../COPYING "$OUT/program/COPYING.txt"
cp "$HERE/package/README.txt" "$OUT/README.txt"
cat > "$OUT/game/PUT YOUR GAME HERE.txt" <<'TXT'
Copy your own copy of Gobliins 2 into this folder:

  INTRO.STK and the other files of the game (DISK2.STK, DISK3.STK, ...)

Copying the game's whole folder here works too.
TXT
echo "done: $OUT"
