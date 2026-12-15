#!/bin/bash
# usage: run-scn2.sh <tag> <base-image>   — fresh overlay on <base-image>, runs SCN2.SH, copies the trace out
SCR=/tmp/claude-1000/-home-zhiyb-noah-re/2601b076-b641-4f35-89e5-7ac22dad378f/scratchpad
H=/home/zhiyb/noah-re/vm/virt
TAG=$1; BASEIMG=$2
for p in $(pgrep -f '^/home/zhiyb/noah-re/vm/virt/bin/qemu-system-mipsel'); do kill $p; done
for p in $(pgrep -f '^python3 -I .*serial-bridge.py'); do kill $p; done
sleep 3
rm -f $H/virt-$TAG-serial.sock $SCR/vm/virt-$TAG-serial.log
cd $H && (BASE=$BASEIMG KERNEL=$H/kernel/build/vmlinux nohup ./run-virt.sh $TAG > $SCR/vm/virt-$TAG-stderr.log 2>&1 &)
for i in $(seq 1 100); do [ -S $H/virt-$TAG-serial.sock ] && break; sleep 0.2; done
(nohup python3 -I $SCR/vm/serial-bridge.py $SCR/vm virt-$TAG $H/virt-$TAG-serial.sock > $SCR/vm/virt-$TAG-bridge.log 2>&1 &)
for i in $(seq 1 240); do grep -aq 'show touch-mode widget' $SCR/vm/virt-$TAG-serial.log 2>/dev/null && break; sleep 0.5; done
sleep 3
$SCR/vm/g.sh virt-$TAG "sh /mnt/UsrDisk/SCN2.SH $TAG" 20 > /dev/null
for p in $(pgrep -f "^$H/bin/qemu-system-mipsel"); do kill $p; done
for p in $(pgrep -f "^python3 -I .*serial-bridge.py"); do kill $p; done
sleep 3
cd $H/img && mtype -i usrdisk.img ::SCN-$TAG > $SCR/vm/scn2-$TAG.txt 2>/dev/null; wc -l < $SCR/vm/scn2-$TAG.txt
