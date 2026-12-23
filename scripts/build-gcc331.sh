#!/bin/bash
# Builds the C compiler proper (cc1) of gcc 3.3.1 for mipsel-linux. The vendor's libmad and
# libid3tag objects (libmadplayer.so) and a few other objects were built with it; see
# `strings -a FILE | grep GCC:`. Assembler, linker and headers are those of the 4.1.2 toolchain.
#   build-gcc331.sh [DIR]     default: ../../build/gcc331 seen from this script
# Result: DIR/mipsel-linux-gcc331, usage: mipsel-linux-gcc331 <flags> -c x.c -o x.o
set -e
here=$(cd "$(dirname "$0")" && pwd); D=${1:-$here/../../build/gcc331}
mkdir -p "$D/src" "$D/b"; D=$(cd "$D" && pwd); cd "$D"
T=gcc-core-3.3.1.tar.bz2
[ -f $T ] || curl -sSfLO https://ftp.gnu.org/gnu/gcc/gcc-3.3.1/$T
echo "56504f57d64e8c379c8fe35f51abf0b9cd55a66d9e7f19401b791cffb0783732  $T" | sha256sum -c
tar -xjf $T -C src --strip-components=1
# Newer compilers do not take a cast as an lvalue.
sed -i 's/\*((void \*\*)__o->next_free)++ = ((void \*)datum);/*((void **)__o->next_free) = ((void *)datum); __o->next_free += sizeof(void *);/' src/include/obstack.h
export CC="gcc -std=gnu89 -fgnu89-inline -fcommon -w -O1 -fno-strict-aliasing"
h=x86_64-pc-linux-gnu
(cd b && ../src/configure --build=$h --host=$h --target=mipsel-linux --prefix="$D/inst" \
    --enable-languages=c --disable-nls --disable-shared --disable-threads \
    --with-newlib --without-headers && make -j8 all-libiberty) > build.log 2>&1
(cd b/gcc && make -j8 cc1 MAKEINFO=true) >> build.log 2>&1
cat > mipsel-linux-gcc331 <<'W'
#!/bin/bash
# cc1 of gcc 3.3.1 with the assembler and headers of the 4.1.2 toolchain on PATH (TC=prefix).
d=$(cd "$(dirname "$(readlink -f "$0")")" && pwd); g=$(${TC:-mipsel-linux-}gcc -print-file-name=include)
a=(); s=; o=
while [ $# -gt 0 ]; do case "$1" in -c) ;; -o) o=$2; shift;; *.c) s=$1;; *) a+=("$1");; esac; shift; done
t=$(mktemp "${TMPDIR:-/tmp}/g331XXXXXX"); trap 'rm -f "$t"' EXIT
"$d/b/gcc/cc1" -quiet -nostdinc -isystem "$d/src/gcc/ginclude" \
    -isystem "$g/../../../../../mipsel-linux/include" -isystem "$g" \
    -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__GNUC_PATCHLEVEL__=1 -D__OPTIMIZE__ \
    -D__linux__ -Dlinux -Dunix -D__unix__ -D_MIPSEL -D__PIC__ -Dmips "${a[@]}" "$s" -o "$t" &&
${TC:-mipsel-linux-}as -KPIC -EL -mips1 "$t" -o "$o"
W
chmod +x mipsel-linux-gcc331; echo "done: $D/mipsel-linux-gcc331"
