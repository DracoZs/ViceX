#!/bin/sh
# Builds ViceX for PengVIn: build/pengvin/libvicex.so, for Linux x86-64.
# tools/package-pengvin.mjs then puts it in the mod's folder and zip.
#
#   pengvin/build.sh                 with c++ (GCC 9 or Clang 10, or newer)
#   CXX="zig c++ -target x86_64-linux-gnu.2.31" pengvin/build.sh
#
# The flags are the ones PengVIn's own SDK builds C++ mods with.
set -eu
cd "$(dirname "$0")/.."
CXX=${CXX:-c++}
out=build/pengvin
mkdir -p "$out/obj"

flags="-std=c++17 -O2 -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -Wall -Wextra -Wno-missing-field-initializers -Isrc -Ithird_party/pengvin"
# GCC marks some symbols so that the library could never be unloaded.
if $CXX --version 2>/dev/null | grep -qi "free software foundation"; then flags="$flags -fno-gnu-unique"; fi

rm -f "$out/libvicex.so" "$out"/obj/*.o
objects=""
jobs=""
for source in src/core/*.cpp src/pengvin/*.cpp; do
    object="$out/obj/$(basename "$source" .cpp).o"
    # All at once: there are under twenty.
    # shellcheck disable=SC2086
    $CXX $flags -c "$source" -o "$object" &
    jobs="$jobs $!"
    objects="$objects $object"
done
for job in $jobs; do wait "$job"; done  # set -e: one that fails ends it
# shellcheck disable=SC2086
# -pthread and -ldl: for the glibc before 2.34, which has them apart.
$CXX -shared -s -o "$out/libvicex.so" $objects -pthread -ldl -Wl,--version-script=pengvin/exports.map -Wl,-z,defs -Wl,-z,now -Wl,-z,relro
echo "$out/libvicex.so"
