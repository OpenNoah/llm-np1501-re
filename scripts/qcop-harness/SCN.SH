#!/bin/sh
# QCop scenario (test harness, run inside the guest): send messages to the running
# qpe between two ftrace markers, then save the whole trace to the UsrDisk.
cp /mnt/UsrDisk/QCOPSEND /tmp/qcopsend
chmod +x /tmp/qcopsend
export QTDIR=/opt/qt-2.3.10 OPIEDIR=/opt/QtPalmtop QPEDIR=/opt/QtPalmtop
export LD_LIBRARY_PATH=/opt/QtPalmtop/lib:/opt/qt-2.3.10/lib:/lib:/usr/lib
export QWS_DISPLAY=LinuxFb:0
export LD_PRELOAD=/opt/qt-2.3.10/lib/libfreetype.so.6
S=/tmp/qcopsend
sleep 5
# the boot prelude turns syscall events off at 45 s: re-enable and start from an empty buffer
echo > /sys/kernel/tracing/trace
echo 1 > /sys/kernel/tracing/events/syscalls/enable
echo "MARK scn-begin" > /sys/kernel/tracing/trace_marker
$S "QPE/System" "setBacklight(int)" -3
sleep 2
$S "QPE/System" "setBacklight(int)" -1
sleep 2
echo "MARK scn-end" > /sys/kernel/tracing/trace_marker
cat /sys/kernel/tracing/trace > /mnt/UsrDisk/SCN-$(cat /etc/trtag)
sync
echo SCN-DONE
