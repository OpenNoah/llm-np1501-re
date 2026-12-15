#!/bin/sh
# QCop scenario (self-contained, fresh overlay): send QPE/System resetWifiStatus() to the
# running qpe between ftrace markers and save the trace to the UsrDisk.
# Usage (guest): sh /mnt/UsrDisk/SCN2.SH <tag>
T=$1
cp /mnt/UsrDisk/QCOPSEND /tmp/qcopsend
chmod +x /tmp/qcopsend
export QTDIR=/opt/qt-2.3.10 OPIEDIR=/opt/QtPalmtop QPEDIR=/opt/QtPalmtop
export LD_LIBRARY_PATH=/opt/QtPalmtop/lib:/opt/qt-2.3.10/lib:/lib:/usr/lib
export QWS_DISPLAY=LinuxFb:0
export LD_PRELOAD=/opt/qt-2.3.10/lib/libfreetype.so.6
mkdir -p /sys/kernel/tracing
mount -t tracefs nodev /sys/kernel/tracing 2>/dev/null
echo 32768 > /sys/kernel/tracing/buffer_size_kb
echo > /sys/kernel/tracing/trace
echo 1 > /sys/kernel/tracing/events/syscalls/enable
sleep 3
echo "MARK scn-begin" > /sys/kernel/tracing/trace_marker
/tmp/qcopsend "QPE/System" "resetWifiStatus()"
sleep 10
echo "MARK scn-end" > /sys/kernel/tracing/trace_marker
echo 0 > /sys/kernel/tracing/events/syscalls/enable
cat /sys/kernel/tracing/trace > /mnt/UsrDisk/SCN-$T
sync
echo SCN2-DONE
