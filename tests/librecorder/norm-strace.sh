#!/bin/sh
# Normalise a qemu -strace log for the librecorder differential run.
# Drops PIDs, pointers, the harness work directory, the library's own mmap/mprotect sizes
# (the reconstructed text is smaller), the vendor RUNPATH probes (a build-machine path) and
# stack-address arguments.
#   usage: norm-strace.sh <strace-log>
sed -E \
  -e 's/0x[0-9a-f]{5,}/PTR/g' \
  -e 's/^[0-9]+ +//' \
  -e 's/ = [^ ]+( .*)?$//' \
  -e 's#/[^"]*/(vendor|ours)/#DIR/#g' \
  -e 's/^mmap\(NULL,[0-9]+,PROT_EXEC\|PROT_READ,MAP_PRIVATE\|MAP_DENYWRITE,3,0\)$/mmap(LIB,PROT_EXEC)/' \
  -e 's/^pipe\(.*/pipe(STACK)/' \
  -e 's/^(uname|_sysctl|brk)\(.*/\1(STACK)/' \
  -e 's/^nanosleep\(.*/nanosleep(STACK)/' \
  "$1" \
  | grep -v -E '^$' \
  | grep -v -E '^(getpid|_sysctl)\(' \
  | grep -v -E '^(open|stat64)\("/home/[^/]*/sdk/' \
  | grep -v -E '^mprotect\(PTR,[0-9]+,PROT_NONE\)$'
