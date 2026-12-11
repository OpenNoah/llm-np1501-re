# Vendor archives (NAS + local)

## NAS layout
JS file browser (no dir listing; ?pid=N pages); get the files from noah-repo.
Top-level pids: IELTS, Linux, Noah=11217, ftp, public, qemu, ...
- Noah/ (11217): AVR, Archive(11233), JZ4740(11234: usbboot1.4b-tools),
  NP2150, NP2300, TF Card C10/C4, VirtualNoah, design, html, images, ipkg,
  jz, jzdump, log, misc, photo, qemu, upgrade.bin
- Noah/Archive/ (11233): Backup, src, **xLab(11761)**, zip
- Noah/Archive/xLab/ (11761): NP1300-sys-for-xLab.7z, xLab-np-v0-0-5.tar.bz2
- ftp/ftp.ingenic.cn/... = Ingenic FTP backup (already mirrored to
  ../build/tc412/ingenic/ with sha1sum.log manifest — see 03-toolchain.md)
Files: Linux/Noah/Archive/xLab/<name>, from noah-repo

## np1501/vendor-arch/ (gitignored)
### NP1300-sys-for-xLab.7z (588,745,182 B)
→ NP1300-sys-for-xLab.tar (796,989,440 B) → **NP1300-sys-1.1.58/** (2008):
- uImage + ramdisk: **Linux-2.6.24.3** MIPS uImage-gzip (same kernel gen as
  np1501!)
- u-boot-nand.bin, uImage-ramdisk_ext2, upgrade.bin (768,105,747 B)
- ui_0.1_all.ipk (15MB): ar → data.tar.gz = opt/QtPalmtop apps ONLY
  (4677 files: 5Assistant/4Amusement/... same app family as np1501)
- embeddedkonsole_0.01_all.ipk, network (binary), pkg.cfg, mk_install,
  mkpkg (x86 ELF packager), 卸载hack.unipk ("uninstall hack")
- **pkg.cfg** = partition manifest: loader(u-boot,nor@0), kernel(uImage,nor@
  0x400000), initrd(ramdisk), root(rootfs.ref,ubifs@ubi0_0), set(Settings),
  prog(**opt.img** = /opt = QtPalmtop+opie, ubifs@ubi0_2), data, usr(UsrFS),
  udisk
- **mk_install**: builds from /home/np1300/release/{Settings,opt,data,UsrFS}
  via mkfs.ubifs (-m 2048 -e 258048 -c N) → ubirefimg → mkpkg pkg.cfg →
  np1300_00000001.bin → upgrade.bin; strips with
  **/opt/mipseltools-gcc4-lnx26/bin/mipsel-linux-strip** (NP1300 = gcc4
  toolchain, NOT gcc 4.1.2!)
- **upgrade.bin format**: binary header (strings "2300", "800000") + cat'd
  partitions (mkpkg strings: "cat %s >> %s", "%s_%08x.bin", checksum).
  opt.ubifs (NP1300-gen libqte+opie libs — 2nd vendor data point) extraction
  DEFERRED: no ubireader tooling here; different compiler limits value.

### xLab-np-v0-0-5.tar.bz2 (230,467,422 B)
Dev rootfs (busybox+runit: runsv/svlogd; apache htdocs incl. XLab/Qt/qt2.3
docs mirror + autoconf/bash/gcc/kernel doc mirrors; python2.5; fontconfig-
2.2.3 build tree under home/nldc; home/mips/np + bin/mnp; home/zw).
49,903 entries; vendor-specific: 44 (jz/np1/noah). Extracted → xlab/ (361
files): usr/lib/opie-1.2.0/include/** (see 06-opie.md), asm/mach-jz4730 +
jzsoc.h vendor SoC headers, .np1000_chk.h, libnp1000_test_lib.so.1.0.0,
np1kill, runOpie, dev nodes (jz_ts, jz-ts, jz_wdt, jz-pw).
In tarball (not extracted): lib/modules/2.6.24.3/kernel/drivers/usb/gadget/
jz4740_udc.ko.
NOTE: rootfs has NO Qt/opie runtime libs (dev infrastructure only).

## Device lineage (synthesized)
NP1000 (2007, xLab dev boards, JZ4730 headers) → NP1300 (2008-2011, sys
1.1.58, kernel 2.6.24.3, gcc4 toolchain, /home/np1300/release) → np1500
(2010-11-02 build, /home/log/gui/np1500/source, gcc 4.1.2 toolchain) →
**np1501 (this firmware, JZ4740)**. Same vendor team (Jimmy/guisong/
zhengwei/zhaoyf), same IME/KeyBD/QPE-IME architecture, same VNC remote
desktop feature, opie-1.2.0 fork carried from 2005 through 2010+.
JZ4730 headers (xlab) ≈ JZ4740 (np1501) — compare with workspace
linux-2.6.24.3 jz tree (mach-jz4740?) when needed.
