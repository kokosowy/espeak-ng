#!/bin/sh
# Builds eSpeak NG for an Amiga system and packs it: program, voices, library, headers.
#
#   sh tools/amiga/build-package.sh aros|morphos|amigaos4 [drawer for the results]
#
# The cross compiler (x86_64-aros-gcc, ppc-morphos-gcc, ppc-amigaos-gcc) has to be in PATH, and a compiler for this computer: it makes the voices, which are the
# same everywhere. With LHa for UNIX (https://github.com/jca02266/lha) in PATH the result is an .lha archive, else a .tar.gz.
set -eu
t=${1:?aros, morphos or amigaos4}
src=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${2:-amiga-package}"
out=$(cd "${2:-amiga-package}" && pwd)
case $t in
  aros)     cc=x86_64-aros; name=AROS-x86_64;   strip="--strip-unneeded -R .comment"; flags=;                  libs= ;;
  morphos)  cc=ppc-morphos; name=MorphOS-ppc;   strip=;                               flags="-noixemul ";      libs= ;;
  amigaos4) cc=ppc-amigaos; name=AmigaOS4-ppc;  strip=;                               flags="-athread=native "; libs="-lpthread -latomic" ;;
  *) echo "aros, morphos or amigaos4"; exit 1 ;;
esac
version=1.53dev-amiga1
work=$out/work-$t
drawer=eSpeakNG-$version
to=$work/$drawer

if [ ! -d "$out/work-host/espeak-ng-data/lang" ] || [ ! -f "$out/work-host/done" ]; then
  cmake -S "$src" -B "$out/work-host" -DCMAKE_BUILD_TYPE=Release -DENABLE_TESTS=OFF
  cmake --build "$out/work-host" -j "${JOBS:-2}"
  touch "$out/work-host/done"
fi
cmake -S "$src" -B "$work/build" -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=$cc-gcc -DCMAKE_CXX_COMPILER=$cc-g++ \
  -DCMAKE_AR="$(command -v $cc-ar)" -DCMAKE_RANLIB="$(command -v $cc-ranlib)" -DCMAKE_C_FLAGS="$flags-ffile-prefix-map=$src/=" -DCMAKE_CXX_FLAGS="$flags-ffile-prefix-map=$src/=" \
  -DCMAKE_CXX_STANDARD_LIBRARIES="$libs" -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DUSE_ASYNC=OFF -DUSE_SPEECHPLAYER=ON -DUSE_MBROLA=OFF -DUSE_LIBSONIC=OFF -DCOMPILE_INTONATIONS=OFF -DENABLE_TESTS=OFF
cmake --build "$work/build" -j "${JOBS:-2}" --target espeak-ng-bin

rm -rf "$to"
mkdir -p "$to/lib" "$to/include" "$to/examples" "$to/licences" "$to/docs"
$cc-strip $strip -o "$to/espeak-ng" "$work/build/src/espeak-ng"
cp -R "$out/work-host/espeak-ng-data" "$to/"
rm -rf "$to/espeak-ng-data/voices/mb" "$to/espeak-ng-data/lang/mb"   # (they need MBROLA)
cp -R "$src/src/include/espeak" "$src/src/include/espeak-ng" "$to/include/"
# one library with the parts it is made of
rm -rf "$work/o"; mkdir "$work/o"
i=0
find "$work/build/src" -name "*.a" | sort | while read -r a; do
  i=$((i + 1)); mkdir "$work/o/$i"; (cd "$work/o/$i" && $cc-ar x "$a" && for f in *; do mv "$f" "$i-$f"; done)
done
$cc-ar cr "$to/lib/libespeak-ng.a" "$work"/o/*/*
$cc-ranlib "$to/lib/libespeak-ng.a"
cp "$src/tools/amiga/say.c" "$to/examples/"
cp "$src"/COPYING* "$to/licences/"
cp "$src/docs/guide.md" "$src/docs/languages.md" "$src/docs/markup.md" "$src/docs/voices.md" "$src/docs/integration.md" "$to/docs/"
sed -e "s#@NAME@#$name#g" -e "s#@VERSION@#$version#g" -e "s#@TAG@#v$version#g" -e "s#@CC@#$cc#g" -e "s#@FLAGS@#$flags#g" -e "s#@LIBS@#$libs#g" \
  -e "s#@GCC@#$($cc-gcc -dumpfullversion 2>/dev/null || $cc-gcc -dumpversion)#g" "$src/tools/amiga/README.txt" > "$to/README"
cp "$src/tools/amiga/drawer.info" "$work/$drawer.info"

cd "$work"
if command -v lha > /dev/null; then
  f=$out/$drawer-$name.lha; rm -f "$f"; lha aq "$f" "$drawer" "$drawer.info"
else
  f=$out/$drawer-$name.tar.gz; tar czf "$f" "$drawer" "$drawer.info"
fi
ls -l "$f"
