#!/bin/bash
# usage: run-scn.sh <tag>  — boot the workspace VM (overlay kept), run SCN.SH, stop, copy the trace out
SCR=/tmp/claude-1000/-home-zhiyb-noah-re/2601b076-b641-4f35-89e5-7ac22dad378f/scratchpad
H=/home/zhiyb/noah-re/vm/virt
T=$1
pid=$(pgrep -f "^$H/bin/qemu-system-mipsel" | head -1); [ -n "$pid" ] && kill $pid
for p in $(pgrep -f "serial-bridge.py $SCR/vm virt-base"); do kill $p; done
sleep 3; rm -f $H/virt-base-serial.sock
cd $H && (KERNEL=$H/kernel/build/vmlinux KEEP_OVERLAY=1 nohup ./run-virt.sh base > $SCR/vm/virt-base-stderr.log 2>&1 &)
sleep 2; (nohup python3 -I $SCR/vm/serial-bridge.py $SCR/vm virt-base $H/virt-base-serial.sock > $SCR/vm/virt-bridge-stderr.log 2>&1 &)
sleep 45
$SCR/vm/g.sh virt-base "echo $T > /etc/trtag; sh /mnt/UsrDisk/SCN.SH" 25 > /dev/null
pid=$(pgrep -f "^$H/bin/qemu-system-mipsel" | head -1); [ -n "$pid" ] && kill $pid
for p in $(pgrep -f "serial-bridge.py $SCR/vm virt-base"); do kill $p; done
sleep 3
cd $H/img && mtype -i usrdisk.img ::SCN-$T > $SCR/vm/scn-$T.txt 2>/dev/null; wc -l < $SCR/vm/scn-$T.txt
