#!/bin/bash
# Build a host (x86-64) Qt-2.3.10 uic from the pristine qt-embedded-2.3.10-free
# sources (vendor-src/qt-2.3.10, downloaded from download.qt.io/archive/qt/2/).
# Needed because our qt-2.3.10 tree has no src/tools/uic (trimmed) and opie's
# library.pro INTERFACES (passwordbase_p.ui etc.) require $(QTDIR)/bin/uic.
# Output: install to $QTDIR/bin/uic (qt-2.3.10/bin/uic).
#
# Host-compat patches applied to the pristine tree (vendor-src/, not git):
#   src/tools/qvaluestack.h: pop() — remove(fromLast()) -> explicit
#     typename QValueList<T>::Iterator temp + remove(it); push() -> this->append()
#     (modern gcc two-phase lookup / overload resolution)
set -e
Q=/home/zhiyb/noah-re/vendor-src/qt-2.3.10/src
W=/tmp/opencode/uic-host
mkdir -p $W/qtcore && cd $W/qtcore
# 1. uic sources (tools/designer/uic + shared + kdevelop integration)
cd $Q/tools/designer/uic
for f in uic.cpp ../shared/widgetdatabase.cpp ../shared/domtool.cpp ../integration/kdevelop/kdewidgets.cpp; do
  g++ -std=gnu++98 -fpermissive -w -c $f -o $W/$(basename $f .cpp).o \
    -I. -I../shared -I../integration/kdevelop -I$Q/kernel -I$Q/xml -I$Q/3rdparty/zlib -I$Q/tools
done
# 2. Qt core for the host: kernel + xml + tools + 3rdparty codecs (skip *_qws, png, ps)
for f in $Q/kernel/*.cpp $Q/xml/*.cpp $Q/tools/*.cpp $Q/3rdparty/tools/*.cpp; do
  b=$(basename $f .cpp)
  case $b in *_qws|qpngio|qpsprinter) continue;; esac
  [ -f $W/qtcore/$b.o ] || g++ -std=gnu++98 -fpermissive -w -c $f -o $W/qtcore/$b.o \
    -I$Q/kernel -I$Q/xml -I$Q/tools -I$Q/3rdparty/zlib -I$Q/3rdparty/tools 2>/dev/null || echo "skip $b"
done
# 3. real qAddPostRoutine (pristine has it only in qapplication_qws.cpp)
cat > $W/postroutine.cpp <<'EOF'
typedef void (*Q_CleanUpFunction)(void);
static Q_CleanUpFunction routines[256];
static int n_routines = 0;
void qAddPostRoutine(Q_CleanUpFunction f)
{ if (n_routines < 256) routines[n_routines++] = f; }
EOF
g++ -std=gnu++98 -w -c $W/postroutine.cpp -o $W/postroutine.o
# 4. stubs for the 236 dangling Qt symbols (GUI/X11/QWS machinery uic never
#    executes): asm call-abort stubs. NEVER stub _Znwm/_ZdlPv/... (libstdc++)
#    or _ZTV/_ZTI/_ZTS (data). Regenerate list:
#      nm -u (all objs) -U minus defined; grep ^_Z; drop allocators+vtables.
#    (see np1501/re/opie/uic-stub-list.txt)
gcc -c $W/stubs.s -o $W/stubs.o
# 5. link: -no-pie REQUIRED (ignore-all PLT relocations break PIE loading)
g++ -no-pie -std=gnu++98 -fpermissive -w -o $W/uic \
  $W/uic.o $W/domtool.o $W/widgetdatabase.o $W/kdewidgets.o \
  $W/qtcore/*.o $W/stubs.o $W/postroutine.o -lz \
  -Wl,--unresolved-symbols=ignore-all
cp $W/uic /home/zhiyb/noah-re/qt-2.3.10/bin/uic
echo "uic installed"; $W/uic 2>&1 | head -1
