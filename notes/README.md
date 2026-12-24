# np1501 vendor-binary reproduction — notes index & status

Goal: reproduce the np1501 (Noah device, JZ4740) vendor firmware binaries
bit-exactly: vendor rootfs extracted → toolchain fingerprinted → matching
cross toolchain built natively (x86_64 host) → qt-2.3.10 + opie rebuilt →
every vendor customization reverse-engineered from the binaries until
compiled output matches byte-for-byte.

## Note files
| file | topic |
|---|---|
| [01-environment.md](01-environment.md) | host env, local trees, CPU correction |
| [02-vendor-firmware.md](02-vendor-firmware.md) | vendor fingerprints, libqte facts, QtPalmtop layout, build dates/trees, runtime env, string harvest |
| [03-toolchain.md](03-toolchain.md) | Ingenic toolchain provenance, prebuilt ground truth, native tc412 rebuild (DONE) |
| [04-qt-build-config.md](04-qt-build-config.md) | vendor libqte build config evidence, configure invocation, link inputs, FILE-symbol comparison, **MT (libqte-mt) build mechanics + mt1 status** |
| [05-qt-customizations.md](05-qt-customizations.md) | vendor source-edit inventory (per file) + round log 1a→ime45 |
| [06-opie.md](06-opie.md) | opie repo dating, vendor snapshot window (pinned [589bf9e74,73ee07a3d)), vendor headers, runOpie lineage, nm* libs, **opie RE rounds 1-27n (libqpe vendor rewrites: qwsEventFilter/StorageInfo closures, eventFilter, Config TU, Np1000 cluster, QPEApplication customizations, MimeType/QPEApp-ctor/setFileTypeToApp convergences; stale-.o trap; QMap/AppLnk inlining-variance families; call-multiset+exact-slot method; paint np1000-title-render full decode; ABI/delay-slot/gp findings; backlog)** |
| [07-vendor-archives.md](07-vendor-archives.md) | NAS inventory: Ingenic FTP backups, xLab archives, NP1300-sys container |
| [08-ime-architecture.md](08-ime-architecture.md) | vendor IME subsystem end-to-end (QPE/IME, InputClass, KeyBD plugins, widget integration) |
| [09-re-tooling.md](09-re-tooling.md) | Ghidra setup, scripts, ELF/GOT address facts, .MIPS.stubs resolver + callcmp2, diff methodology, C.n uid artifact, traps |
| [10-noah-libs.md](10-noah-libs.md) | vendor-only-library reconstruction program: librecorder (28a) + libnmdesktopbase (28b) in detail, cmp-dynfuncs tooling, **all-library status table** |
| [11-libnmturnon.md](11-libnmturnon.md) | libnmturnon (NMTurnonDisplay/NMTurnonLabel) reconstruction, rounds 1-4, approximation audit |
| [12-libnm.md](12-libnm.md) | libnm (611 exports, NM* widget classes) reconstruction + approximation audit |
| [13-libmadplayer.md](13-libmadplayer.md) | libmadplayer = upstream libmad 0.15.1b + libid3tag 0.15.1b + madplay 0.15.2b + vendor mp3wrap.c; audit |
| [14-scical-libs.md](14-scical-libs.md) | libsciparser + libscical + scical app: parser/formatter/state-machine RE, difftest harness, audit rounds 2-8 |
| [15-rmanager.md](15-rmanager.md) | rmanager file manager (11 classes + main) reconstruction + approximation audit |
| [16-vle.md](16-vle.md) | VLE 电学实验室 (virtuallab suite): baseline + **reconstruction complete (§117, 2026-12-23: 1569/1664 functions identical, the other 95 proved equal or read; 56 example circuits equal to the vendor; behaviour changes and code moves for ports in §117)**; history: — the rich-text cluster (16/16) + CTextEdit (42/42) COMPLETE; **the +36 secondary-vptr mystery SOLVED** (Qt 2.3.10 `QWidget : QObject, QPaintDevice` — standard MI, MyToolBar unblocked) + NK2SkinButton decoded + **MyToolBar / NK2LineEdit / VLPainter (COMPLETE — the FP arc trio + vlatan done) / NK2Widget / NK2Window reconstructed** (the {func,0} pair table = the member-fn-ptr constants, reproduced; **the vendor vtable-encoding mystery SOLVED — vtables COMPLETE: locals baked, imports relocated**) + **the NK2 framework bases COMPLETE** (NK2Dialog/Widget/Window) + **the cfc1-dance mystery SOLVED (the vendor's double→int = this toolchain's trunc.w.d macro — plain C casts compile instruction-identically)** + **the arc trio reachability CORRECTED post-8eH (the trio IS reachable — VLEDraw::Draw_ZLFDJ/Draw_ZLDDJ/makeFactImageSymbol call Pie/Arc; the original "dead code" claim was a scanner bug; the live-code FP quirks reproduced literally)** + **vlColorLabel : QLabel + ColorPanelButton : QFrame + vlColorDialog : NK2Dialog reconstructed (8eI/§38ds + 8eJ/§38dt + 8eK/§38du — THE COLOUR-DIALOG FAMILY COMPLETE, LIVE; the +92 mystery = QWidget::bg_col; the family is crash-if-run §9c — stubbed + documented; the §9c setGeometry intent reconstructed; the 1708 B dialog ctor fully decoded — the 30-colour grid + preview + OK/Cancel + QAccel; our vtable 528 B = the vendor's + the _ZThn168_ thunks confirm the iface MI; the label's mouseReleaseEvent WIRED)** + **NK2SkinButton's deferred trio implemented (8eL/§38dv — setIconSet + pixmap×2; the state-bit identities resolved: widget_state&WState_Disabled ≡ !isEnabled(), buttonDown ≡ isDown(); the fallback check DEAD; drawButton decoded-shaped + deferred with scoping)** + **MyToolBar::setChildNo implemented (8eM/§38dw — all the 8eC pending QGList items resolved: the autoDelete guard ([children+4] = QCollection::del_item), the QGListIterator local-subclass pattern (protected ctor/get/operator++), the `new QObjectList` vptr-fixup shape, the no<0 clamp, the return = the child's final index, the vendor's temp-list leak reproduced literally)** + **NK2SkinButton COMPLETE (8eN/§38dx — drawButton implemented: the clut paths, flag253 = the bottom-edge line, flag254 = the border, AlignCenter text with the isDown()*2 offset, the §9c disabled-setPen documented + skipped, the clut SIZE path's vendor nonsense reproduced literally)** + **NK2MultiLineEdit reconstructed (8eO/§38dy — the §38dn "no ctor" question resolved: the two UNNAMED identical ctor bodies with NO callers — the class is NEVER instantiated; the ctor inline — no symbol; the five overrides = base + tail signal, all size-identical; paintEvent = the type-confused QTableView::paintEvent tail — stubbed; the vtable 680 B size-identical)** + **NK2SkinLabel reconstructed (8eP/§38dz — THE §9c MYSTERY SOLVED: the import stubs = PLTGOT[0] + the t8 dynsym index; the GOT→dynsym mapping sym = got_idx − 88; the 571 zero slots = UND symbols without stubs; all 6 NK2SkinLabel ctor calls + 7 of the 8 previously-unresolvable §9c slots RESOLVED; QLabel : QFrame discovered — the QFrame setters inherited; the vtable 524 B + C1 600 B size-identical; m_iMargin never written (always 0); the text param dead + m_state vestigial)** + **the §9c FORWARD-FIX round APPLIED (8eQ/§38ea — 9 sites across 5 classes: the colour family's base calls + Qt::black borders + the disabled-pen Qt::gray (the 8eN slot-address transcription error corrected) + NK2MultiLineEdit's QTableView::paintEvent/setFrameStyle (the QMultiLineEdit : QTableView CORRECTION — the 8eO type-confusion claim was WRONG); four EXACT size matches (the three 28-B tail calls + paintEvent 308); the crash-if-run theory retracted)** + **NK2 finishing cluster (8eR/§38eb — NK2TabItem::paintEvent implemented (the active-gated pixmap + the noah font + the AlignCenter text); count()/NK2Widget-ctor mangling fixes; isSelected scoped (never called)) + **NK2MessageBox COMPLETE (8eS/§38ec — the detail2 prototype fix + setIcon(QPixmap))** + **NK2Table COMPLETE (8eT/§38ed — QTable : QScrollView; the vtable 836 + ctor 96 + signals EXACT)** + **NK2WaitDialog COMPLETE (8eU/§38ee — the 50-ms/180-s timers; the §9c setPalette/Qt::white resolutions; procOneStep/stop/paintEvent/vtable 524 EXACT; the dead OPIEDIR fn → setGeometry(0,0,1,1))** + **NK2SpinBox COMPLETE (8eV/§38ef — QSpinBox : QFrame, QRangeControl; the INLINE ctor; initUI = the hidden arrows + TWO NK2SkinButtons + 4 connects; six methods ALL SIZE-EXACT; vtable 580 + staticMetaObject 384 EXACT)** + **NK2Config COMPLETE (8eW/§38eg — groupIsEmpty; the HLS cluster scoped to the canvas round)** + **NK2InputDialog COMPLETE (8eY/§38ei — the hub; setType/tryAccept/accessors/vtable 528 EXACT; the 确定/撤销 ctor; getText stubbed+blueprinted)** + **NK2Mp3 COMPLETE (8eZ/§38ej — the +40 block = QValueList<QString>; stop's teardown = clear() inlined; playMp3 STATIC)** + **play gate EXACT + the unreachability proof (8fA/§38ek — the body deferred as dead code)** + **VLECanvasView SKELETON + 8 methods (8fB/§38el)** + **VLECanvasView round 2 (8fC/§38em — createObject the 26-case dispatcher, the data model globals named, initGlobalVar 128=128 + backgroundColor 72=72 EXACT)** + **VLECanvasView round 3 (8fD/§38en — toCreateObject/repairObject/do_found_lian2 REAL)** + **round 4 (8fE/§38eo — changePictureOrSymbol REAL; the FLOAT-coordinate discovery)** + **round 5 (8fF/§38ep — the save/load FILE pair REAL; the pic[] 200×16 decoded)** + **round 6 (8fG/§38eq — do_found_lian1 REAL; the wire segment)** + **round 7 (8fH/§38er — createQuXian REAL)** + **round 8 (8fI/§38es — createHeiHeZi REAL; the warning-slot-pair correction)** + **round 9 (8fJ/§38eu — createErJiGuan REAL)** + **round 10 (8fK/§38ev — createJiuLiuFaDianJi REAL; bmp_fact_two_obj resolved)** + **THE CAMPAIGN 8fL→8gBN (§38ew-§38ll)**: ~18 more create* REAL (JiDianQi…DanDanKaiGuan) + the dialog-gated five decoded comment-only + **THE MOUSE-INTERACTION PATH COMPLETE** (the mouse trio 8gA-8gC + findObject 8gD + find_obj_to_move REAL 8gW + the move* family + do_creat_dianxian + find_dianxian_xy + make_dlk_* + found_first_jie + deleteObject decoded) + **THE SIMULATION CORE COMPLETE** (the HLS cluster fact_to_obj/write_answer/write_hls/NK2_HLS_fun 8gAA-8gAD + the deal_* family 8gAE-8gAG) + turnObject/newProject/redraw/haveAdjustedObject/procLongPress/setKey/auto_make_dotxy/initPopupMenu/initUI REAL + **THE FILE-I/O ARC** (readDataList 19644 FULLY MAPPED + REAL-transcribed 8gAU-8gB2; saveDataList 48964 — 10/13 sections REAL 8gB7-8gBA, the GBK marker-table breakthrough) + **THE GOT-SLOT RESOLUTION KEY** (8gBC — .got→.MIPS.stubs→li t8,sel→.dynsym) + the image rotation REAL (makeFactImageTurn_90/180 8gBD; loadFactImage BLOCKED on the runtime-loaded source QImages §38ld) + **THE VLEDraw CLASS**: the structure COMPLETE (the VLPainter member @+40 + the sizeof-304 BUILD-VERIFIED lock 8gBH) + redraw() IMPLEMENTED (the 13-member hub 8gBJ) + redrawFunGraph/Draw_heihezi/Draw_pic/Draw_xianquan_and_citie REAL (4 of the 15 — 8gBL/8gBK/8gBM/8gBN) + ~~THE TWO DEAD COLOUR SLOTS~~ (**CORRECTED by the 2026-12-18 audit** — 0x646F10/0x647520 are the loader-bound imports Qt::black/Qt::red; the redraw family is live; see [../audit/README.md](../audit/README.md) + §38lm)**; the NK2 CLASSES COMPLETE — vendor-only **670** T/W remain (re-measured 2026-12-18: VLECanvasView 9 + VLEDraw 27 + the other classes 217 + the vle* family 202 + VLEVarbCurve 42 + VLEMainWindow 34 + the free functions 35 + NK2 1) — a complex/messy multi-session front |
| [17-engspirit.md](17-engspirit.md) | engspirit 宠物创世纪 (pet / vocabulary game, -O0 build): baseline, method, reconstruction in progress (round 1: startup path, 61/61 identical) |
| [18-fonts.md](18-fonts.md) | the firmware font set (fontdir, noah BDF/QPF, HiFont MiniType .mtf), the vendor FreeType 2.1.10 + `minitype` driver, the MiniType format, conversion to TrueType (scripts/fonts; verified identical) |
| [19-cedict.md](19-cedict.md) | cedict 汉英大辞典 (Chinese-English dictionary, -O2 build): reconstruction complete; 222/224 exported functions identical (the rest documented and emu-checked), layout (unit-at-a-time order search, .bss order), vendor quirks, VM run vendor/ours/vendor |
| [20-newecdic.md](20-newecdic.md) | newecdic 新英汉 (English-Chinese dictionary, -O2 build, cedict's sibling): reconstruction complete; 229/230 exported functions identical (main documented), all 68 unexported identical, .data/.bss addresses identical, layout search, cedict/newecdic comparison table for the rest of the family, vendor quirks, VM run vendor/ours/vendor |
| [21-dict-libs.md](21-dict-libs.md) | the dictionary-family vendor libraries (libSysThread, libspeakword, libDictQuery*, libCaptureWord, libDictSetup, libreadafter, libNMCommonWidget, libStudyEngine, libdictDataParser, libNMGui, libDictEngine, libTTS glue, libNETEngine/_EC/_CE): survey, per-library reconstruction; libSysThread complete (12/12, all allocated sections byte-identical, VM); libspeakword complete with residuals (C, 15/17, layout and section addresses identical, VM harness output identical); libTTS glue complete with residuals (73/82, vendor engine linked from a copy or stubbed, VM engine calls/PCM identical, engine-replacement contracts); libDictQueryServer complete (23/23, sections identical but for two swapped compiler-generated destructors, VM harness identical); libDictQueryClient complete (32/32, every allocated section identical, VM harness identical); libCaptureWord complete with residual (36/37, only showWordDetail's register allocation differs, VM harness identical); libDictSetup complete (34/34, every allocated section identical, VM harness identical); libreadafter complete with residuals (59/60, `event`'s bool sibling calls not reproducible; function order differs; VM harness identical); libNMGui complete with residuals (327/338, Qt 2.3 rich text renamed NMQ* plus the vendor's selection, built without -fPIC, VM harness identical); libNMCommonWidget complete with residuals (261/269, 14 widget classes, every section the vendor's size but .text (0x10 short), other sections differ only by that shift and the function order, ~16 functions out of order, VM harness identical); libdictDataParser complete with residuals (208/210, 20 objects with ParseFactory and 18 parser classes, every section the vendor's size, .data identical, all entries of the firmware's dictionaries parse identically); libDictEngine complete with residuals (480/534, all sections the vendor's size and address, the rest checked by an equivalence checker or reading, qemu-user harness identical, short VM run); libNETEngine, libNETEngine_EC, libNETEngine_CE (prodic's engines, C -O0) complete with one residual instruction (EC 42/43, CE 45/46 with branches compared, 2026-12-22: unzip_mixedstring's `bne` operand order; shared helper objects, every other allocated byte identical; qemu-user and VM harness identical on 计算机.dic and synthetic CE files) |
| [22-libnmui.md](22-libnmui.md) | libnmui.so.1 (file browser, rename and save dialogs, NMQIconViewItem, NMFileTypeIconSet) reconstructed from Ghidra + rmanager's copy + upstream Opie filebrowser: 254/263 exports identical (2026-12-22 with branches compared; was 255: lastDir's `beq` operand order), `make check` identical, the 8 residues documented and emu.py-equivalent; VM (VLE, rmanager, photo) identical; library vs rmanager differences |
| [23-libpcre.md](23-libpcre.md) | libpcre.so = unmodified upstream PCRE 6.3 (default config, no POSIX/C++ wrappers): -O2 build, every allocated section + .pdr byte-identical, `make check` identical; qemu-user pcretest and VM (eedic wildcard lookup) identical |
| [24-libfreetype.md](24-libfreetype.md) | libfreetype.so.6.3.8 = upstream FreeType 2.1.10 (+ `minitype` in ftmodule.h) and the vendor `minitype` driver for the HiFont .mtf fonts, reconstructed: 270/278 exports identical (2026-12-22 with branches compared; was 272), `make check` identical; driver behaviour byte-identical in qemu-user (all 3 fonts, many sizes, render, embedded bitmaps, do_hinting) and VM (SciCal); 25/34 driver functions identical, 2 differ only in a branch's operand order, 1 in registers only, 6 not identical (emu.py-checked; 2026-12-22, was 27/34 before branches were compared) |
| [25-libmplayer.md](25-libmplayer.md) | libmplayer.so: MPlayer 1.0rc1 + bundled FFmpeg + the vendor layer (Mp4*/Player* API, PlayMp4MediaFile_ main loop, ipu_* rectangles, XOR stream descrambling), reconstructed: upstream rc1 files + RE: vendor deltas (removed/kept messages, two PlayMp4MediaFile_ bugs, the SIGTERM invalid free, the unclipped draw_slice), mem_np.c (the extra vendor object); 1157/1214 exports identical (strict fdiff), `make check` identical, .data/.rodata the vendor's layout and size; qemu-user harness 17/17 identical, VM (engspirit intro, vainteract) same as the vendor |
| [26-gradedic.md](26-gradedic.md) | gradedic 分级词典 (graded English dictionary, -O2 build, newecdic's family): reconstruction complete; all 202 exported functions identical, all 73 unexported identical, every section at the vendor's size and address, .data identical; layout search with gcc 4.1's emission order explained (static-initialiser placement solved, 234/256 functions at the vendor's address); vendor quirks; VM run vendor/ours/vendor |
| [27-standingdic.md](27-standingdic.md) | standingdic 常备词典 (six English reference lists, gradedic's family): reconstruction complete; all 169 exported and all 59 unexported functions identical, `make check` identical, every loaded section at the vendor's address and size, .data/.bss identical; 167/201 functions at the vendor's address (the static-initialiser residue in detail shown not to depend on source order); TranslateCanceler's older revision shared with gradedic (dictcommon); VM run vendor/ours/vendor |
| [28-ancientchi.md](28-ancientchi.md) | ancientchi 古汉语词典 (classical Chinese; first app of the second dictionary family, Display/WordList/DictInfo): reconstruction complete; all 200 exported and all 62 unexported functions identical, `make check` identical, every loaded section at the vendor's address and size, .data/.bss identical; 171/205 exported functions at the vendor's address; GetButtonImage needs one unused header; TranslateCanceler's second-family revision shared (dictcommon/translatecanceler_v2.h); VM run vendor/ours/vendor |
| [29-newtech.md](29-newtech.md) | newtech 新科技英汉/汉英词典 (science and technology, EC and CE; second-family app): reconstruction complete; all 220 exported and all 69 unexported functions identical, `make check` identical, every loaded section at the vendor's address and size, .data identical and the .bss statics at the vendor's addresses; 181/225 exported functions at the vendor's address; the .bss order of file statics follows the source order of the referencing functions; the NT* engine declarations from dictengine.h; VM run vendor/ours/vendor (EC only) |
| [30-oxforddict.md](30-oxforddict.md) | oxforddict 牛津词典 (the Oxford user dictionary, .ox; second-family app): reconstruction complete; all 126 exported and all 21 unexported functions identical, `make check` identical, every loaded section at the vendor's address and size, .data and the .bss variables at the vendor's addresses; 120/131 exported symbols at the vendor's address (display: four functions emitted early); IsSubString returns an int; the QWS QChar byte order (the phonetic mark is U+0003); the OX* and ParserBase declarations from the library headers; VM run vendor/ours/vendor with a 牛津词典.ox user dictionary |
| [31-lmdd_dict.md](31-lmdd_dict.md) | lmdd_dict 朗文当代 (the Longman contemporary dictionary; second-family app): reconstruction complete with residues; 270/275 exported functions identical (the rest commented in the source: register allocation, block order) and 61/62 unexported, `make check` identical, .text 0x10 shorter; 122/279 exported functions at the vendor's address (display, wordlist out of order); the Lmdd*, LmddEntryParser, libmadplayer and changeButtonFlag declarations from the library headers; VM run vendor/ours/vendor pixel-identical over 49 frames |
| [32-modernchi.md](32-modernchi.md) | modernchi 现代汉语 (the modern Chinese dictionary; second-family app): reconstruction complete with residues; 201/202 exported functions identical (nextWord commented in the source) and all 59 unexported, `make check` identical, .rodata/.data/.bss/.got sizes and every .bss variable's offset as the vendor's and .text too; 130/206 exported functions at the vendor's address (display, wordfollowwindow out of order); the XH_*, XHSYParser and setCommonText declarations from the library headers; VM run vendor/ours/vendor pixel-identical over 43 frames apart from the cursor and clock |
| [33-idiomdic.md](33-idiomdic.md) | idiomdic 成语大辞典 (the idiom dictionary; second-family app): reconstruction complete with residues; 225/226 exported functions identical (nextWord commented in the source) and all 64 unexported, `make check` identical, every loaded section at the vendor's address and size, .data identical and the .bss variables at the vendor's addresses; 201/341 functions at the vendor's address (wordlist, display partly out of order); a function's position in its file changes gcc's code (three functions became identical by order alone); the Idiom*, CB* and IDIOMParser declarations are in the library headers; VM run vendor/ours/vendor pixel-identical over 58 effective frames apart from the cursor and clock |
| [34-newstandard.md](34-newstandard.md) | newstandard 新课标 (the new curriculum standard English dictionary, with tests; second-family app): reconstruction complete; all 340 exported and all 101 unexported functions identical, `make check` identical, .data identical, every exported variable at the vendor's address, every section of the vendor's size; the `Nkb_*` declarations are in libDictEngine/nkbengine.h, which engspirit uses too; the unexported counts of the ten earlier dictionary apps re-measured after an acmp.sh bug: all were right; short VM run equal to the vendor |
| [35-prodic.md](35-prodic.md) | prodic 专业词典 (the reader of the *.dic subject dictionaries, over libNETEngine_EC/CE; second-family app): reconstruction complete, all 242 exported and all 46 unexported functions identical, `make check` identical, every section of the vendor's size; the entry window's GetButtonImage and some inline destructors are at another place; what made the last functions identical here and in a second round over five others (header count, block frequencies, gcc's max-aliased-vops limit, int or long, arrays in structs), useful for other apps' residues; short VM run equal to the vendor |
| [36-searchall.md](36-searchall.md) | searchall 诺亚词霸 (the search across all dictionaries, over libDictEngine; its attribute windows are an older libStudyEngine; second-family app): reconstruction complete with residues; 331/338 exported functions identical (the rest commented in the source: operand order, registers, block placement) and all 85 unexported, `make check` identical, every section of the vendor's size but .text (64 bytes short); VM run of vendor, ours, and ours with our libDictEngine: no difference in behaviour found |
| [37-eedic.md](37-eedic.md) | eedic 英英词典 (the English-English dictionary; first app of a third dictionary family with a window controller framework, shared with abbrevdic): reconstruction complete, 318 of 319 exported and all 100 unexported functions identical (one residue: block order), `make check` identical, all data references checked; the framework; short VM run equal to the vendor |
| [38-abbrevdic.md](38-abbrevdic.md) | abbrevdic 缩略语 (the dictionary of abbreviations; second app of eedic's family, sharing its framework in noah-apps/dictcommon/wndframe): reconstruction complete, 310 of 311 exported and all 104 unexported functions identical (one residue, the same as in eedic), `make check` identical, all data references checked; differences from eedic, dead pronunciation code; short VM run equal to the vendor |
| [39-cartondic.md](39-cartondic.md) | cartondic 动漫词典 (the cartoon dictionary: pictures and music for each word; the firmware has no data file for it): reconstruction complete, 240 of 242 exported and all 56 unexported functions identical (two residues of 4 lines, order of loads and compare operands), `make check` identical, all data references checked; related to multinational and graphicdic; the vendor binary crashes at a word without music; short VM runs with a synthetic data file and with the vendor's own (from its download site) equal to the vendor |
| [40-bluestorm-theme.md](40-bluestorm-theme.md) | the window decoration and style plugins: libbluestorm (new, from Flat: PNG title bar and buttons, DesktopTheme button width, caption cut with "...") 21/21 functions identical; libtheme (upstream Opie theme style + the vendor changes: resource pixmaps, DesktopTheme picks bluestorm/blackstorm, palette/button/menu tweaks) 184/185 identical; `check` identical for both; layout residue = function order; ODEBUG=0 native option; VM screenshots under both themes identical to the vendor plugins |
| [41-handbookcase.md](41-handbookcase.md) | HandBookcase 图书搜学 (book packs: search, catalogue, text view through libTxtView, bookmarks; -O2 build) with the shared NK2 framework (noah-apps/nk2public) and WikiHandPublic sources: `make check` identical; all 1483 functions present; 875/962 functions identical (2026-12-23, resolved addresses), 300 of the 339 unexported ones identical, the other functions run with branch coverage or read, the cipher library built with GCC 3.3.1 like the vendor's and identical but for 2 functions; pack code equal to the vendor's on all 14 packs (harness), 64-bit safe records; VM runs (vendor / ours / ours with our libTxtView / vendor, with catalogue and full-text search) identical in the app; residues and order listed |
| [42-nmdesktop.md](42-nmdesktop.md) | libnmdesktop, the np1000 desktop plugin qpe dlopens (status bar, page wheel, icon pages with drag/wobble, sub-menu window, task manager, launch animation): new source in opie-vendor/noah-libs/libnmdesktop; 363/373 functions identical (strict sweep), `make check` identical, file size and .data identical; residue: register/block layout in 10 functions, function/string/table order in 2 units; VM scenario 29/32 screenshots identical to the vendor, the 3 others timing |
| [43-nminputmethod.md](43-nminputmethod.md) | the input-method stack (libimemodule, 13 plugins in plugins/nminputmethod, libkeymode, libnmime_* engines; libchshw third-party): survey; step 2 done — libimemodule 23/25, libkeymode 39/42, libnmime_pinyin (C, -fno-unit-at-a-time; qemu-user harness identical), libtouch-pinyin 79/92 functions identical with `check` identical; step 3: libnmime_wubi and libnmime_bushou (harnesses identical), libtouch-wubi 78/92, libtouch-bushou 81/93; libnmime_gupinyin (harness identical) and libtouch-gupinyin 76/89; libnmime_bihua (harness identical) and libtouch-bihua 77/89; libnmime_japan (harness identical) and libtouch-japan 77/89; libnmime_korea (harness identical) and libtouch-korea 78/91; libtouch-handpanal 119/138 (vendor libchshw via `LIBCHSHW=`, not committed); libtouch-mode (the tab bar) 158/179; gcc 4.1's file-wide register/schedule coupling, emission order and the moc `C.N` probe; VM pinyin, wubi, bushou, gupinyin, bihua, japan and korea input pixel-identical to the vendor stack apart from the cursor blink, as are all tabs of the mode bar; handwriting too, except the last recogniser candidates, which vary between vendor runs as well |
| [44-vlo.md](44-vlo.md) | VLO 光学实验室 (virtuallab suite; np1380 firmware only): survey (np1380 reference, 1682 exports; shares the NK2/VL*/CRichText layers with np1380's VLE, 897/916 identical; np2150's build is a later revision); the np1380 binary runs on the np1501 VM (one vendor crash: tap-placed lens, radius 0); noah-apps/VLO: every class written and strictly linked, strict sweep 1353/1678 exported (weak 320/326), unnamed 257/366; ours = vendor on the VM (main window, placing, move animation); host 64-bit syntax check clean |
| [45-vlm.md](45-vlm.md) | VLM 力学实验室 (virtuallab suite): survey (2036 exports; 912/933 framework functions identical to np1501's VLE, 147/258 of VLE's renamed classes; 845 VLM-only functions / 1.18 MB); noah-apps/VLM: shared layers copied from VLE, VLMMainWindow, model globals and records, VLMToolBox, the canvas startup path (VLMCanvasView/VLMDraw/VLMCoordItem/VLMPainter, deal_new_all), the simulation kernel, play/stop/procTiming, the notes (str_bl_to_str, Draw_zhu_shi/_s), the program interpreter (vlmcal.cpp), variables, apparatus, vectors and strobe images (vlmdraw.cpp complete); all 44 example experiments run tick for tick as the vendor's (qemu-user); canvas editing, save(), the property, curve and settings windows (§12); every named vendor function exists, 112 uncalled ones without a symbol do not; verified against the vendor instruction by instruction (§13); 1825/2033 common functions identical |
| [46-libbtsoft.md](46-libbtsoft.md) | libbtsoft.so, the search engine of the book packs: CLucene 0.9.10 with the vendor's changes (as patches; upstream sources included unmodified) and the vendor's read_zip, TcharAnalyzer, ZIPDirectory; 2056/2130 functions identical, `make check` identical; 1898 searches on 13 real packs equal for vendor, ours and x86-64 |
| [47-longman.md](47-longman.md) | longman 朗文双解 (Longman English-Chinese dictionary, newecdic's family; the firmware has no data file for it): reconstruction complete, 256 of 259 exported and all 77 unexported functions identical (three residues: main as in newecdic, one block placement, one merged copy of a block), `make check` identical, all data references checked; the format of longman.bin against longmandd.bin; VM runs with a data file converted from longmandd.bin and with the vendor's own (NP2150 firmware) equal to the vendor |
| [48-translate.md](48-translate.md) | translate 双向翻译 (text and file translation English-Chinese and Chinese-English; the two translation engines are a commercial product, 译星 Transtar, and are not in the repository: `make ENGINEDIR=<dir>`): the application is complete, all functions identical but 6, which were read; VM runs equal to the vendor |
| [49-vlc.md](49-vlc.md) | VLC 化学实验室 (virtuallab suite): survey (1791 exports; np1501 framework revision, as VLE and VLM; 758 VLC functions / 939 KB; reagent, equation and container records mapped); noah-apps/VLC complete: 1616/1791 functions identical, the other 175 proved equal or read; the 197 experiments of the example packages, all dialogs and the joining of parts run equal to the vendor under qemu-user; vendor faults; list for a port |
| [50-multinational.md](50-multinational.md) | multinational 多国语 (one program for ten dictionaries between Chinese and Japanese, Korean, Russian, French, German; `*.lan` files found by a search; sibling of cartondic): reconstruction complete, 285 of 290 exported and all 67 unexported functions identical (residues: QMap inline copies in two functions, block order in two, a layout constant), `make check` identical, all data references checked; the vendor binary recurses until it crashes if its list file can't be written; short VM run equal to the vendor |
| [51-graphicdic.md](51-graphicdic.md) | graphicdic 图解词典 (picture dictionary: pictures by class with numbered objects, their words and sound; `*.tjd` files found by a search; sibling of cartondic): reconstruction complete, all 138 exported and all 39 unexported functions identical, `make check` identical, all data references checked (not byte-identical: the compiler's copies of one constructor and destructor are in another order); the vendor binary crashes on every normal quit; short VM run equal to the vendor |
| [52-classdic.md](52-classdic.md) | classdic 分类百科 (English words by subject: 12 subjects, 180 texts in `FenLDict.bin`; sibling of standingdic): reconstruction complete, 91 of 93 exported and all 37 unexported functions identical (residue: two registers swapped in both `initList`), `make check` identical, all data references checked; short VM run equal to the vendor |
| [53-userdic.md](53-userdic.md) | userdic 自建词典 (the user's own words in `userdict.bin`: list, entry, add/change; relatives in ancientchi and prodic): reconstruction complete, all 118 exported and all 21 unexported functions identical, `make check` identical, all data references checked; renaming a word to an existing one loses the entry (vendor bug); short VM run equal to the vendor, with identical dictionary files; its library libNMPhoneticEdit (phonetics input line and keyboard): 45/45 exported identical, every loaded section byte-identical but one symbol size, table of the 46 phonetic characters with the font they need |
| [54-vlp.md](54-vlp.md) | VLP 初中物理实验室 (virtuallab suite, the middle-school physics lab): noah-apps/VLP complete: 1790/1909 functions identical, the other 119 compared as flow graphs or read; `make check` identical, `.data` equal, all functions without a symbol present; host 64-bit check clean; 323 pairs of screens equal to the vendor (qemu-user, real settings) |
| [55-dms.md](55-dms.md) | dms 数学画板 (dynamic geometry; bin/dms, libdms 4.2 MB, libdmsgiac, mimeTeX, Giac, GMP, MPFR): bin/dms complete (599 of 607 functions identical, same behaviour in the VM), libdms written but for DMSHandle (6589/6968 functions identical), libdmsgiac not begun; GMP 4.1.2 and MPFR 2.2.1 are unmodified upstream, mimeTeX 1.64 with a 58-line patch, Giac 0.6.3 not found (0.6.1/0.7.1 cover 68 % of its functions); plan and open decision on the upstream sources |
| [56-newword.md](56-newword.md) | newword 生词库 (the word book: groups of saved words for English and Chinese, in `WordBook.bin`): reconstruction complete, all 156 functions identical, `make check` identical; vendor bug: a group whose name starts with the default group's name is opened, renamed and deleted as the default one; short VM run equal to the vendor, with identical word books; list for a port |
| [57-lsjl.md](57-lsjl.md) | lsjl 回顾 (the history of looked-up words, `HistoryRecord.bin`): reconstruction complete, all 77 functions identical at the vendor's addresses, all loaded sections byte-identical but for one unused number, `make check` identical; short VM run equal to the vendor; list for a port |
| [58-neplayer.md](58-neplayer.md) | neplayer 动画演示 (the vendor's player for `.nwf` movies, with nine libraries of its own): the program complete, 153 of 159 exported and 53 of 54 unexported functions identical (residues: registers in four functions; two only lie at a shifted address; one is libc's); libOSAL 35/35, libAbstractLayer 182/182, libGetRandomWordListEngine 5/5, libnflash_ctrl 269/269, libNeplayerEngine 131/132, libnflash_nor_ctrl 262/263, libnepexam 274/274, libNepStudyWords 252/252, the handwriting class of libNMqHWInput 70 of 74 but for shifted addresses; `make check` identical, no data object differs; VM run equal to the vendor, started by its four callers too; the movie format; what a host needs in place of the last three (tried on the VM); 100 of the 159 shipped movies are Flash files and need libplayer.so, another company's Flash player, which is left out |
| [../audit/README.md](../audit/README.md) | **audit log** (separate): independent audits of the work and these notes; findings, corrections applied, open fixes |

Companion ledger: [../re/libqte-trim-map.md](../re/libqte-trim-map.md) — per-round
evidence chain + define list (authoritative for the qconfig reconstruction).

**Audit log:** [../audit/README.md](../audit/README.md) holds independent audits of the
work and the notes, with detailed reports per component. **2026-12-15 audit:** the build and
tool numbers mostly reproduce, but LOGIC differences from the vendor were found in
librecorder, libnmturnon, libnm, libscical, rmanager and libqpe (NMQMainWindow::event), and
several verification claims were overstated. The notes below carry inline
"[audit 2026-12-15]" corrections. **2026-12-15 fix pass:** the audit's LOGIC/DEAD findings
were then applied as source fixes (opie-vendor `noah-libs-work`, commits `a103b970e`..
`f559ec93c`, 11 commits): libqpe NMQMainWindow::event, libscical F1-F4/F7 (+ the export delta
is now EMPTY), SciCal `<qglist.h>`, libnmturnon 2a-2f (gotoPlayCarton/showCarton now
vendor-exact), libnm findings 1-12 + RCBButton, librecorder D1/D2/D7/D8, libmadplayer D2, the
rmanager S2 tr-context + seven NMFileView fixes, and the test-harness/comment defects. Each is
build+`make check` verified (difftests/harnesses re-run green where they exist); the Qt/C++
behaviour fixes are read-verified against the vendor disassembly. The larger rmanager
reimplementations (S1 moc tables, S3 dialog caching, paste/cut/copy/del, itemClicked/
currentItemChanged, ButtonClicked), the libnm classes the audit paused on, and the qt/opie
source-form items remain **pending** — see the "2026-12-15 fix pass" section of the audit log.

## Status (noah-libs reconstruction, 2026-12-15)

The vendor-only pieces of the ProgFS stack are rebuilt as source under
`opie-vendor/noah-libs/<lib>/` and `opie-vendor/noah-apps/` (branch
`noah-libs-work`); RE logs and per-library approximation audits are notes
10-15. Every library builds with the vendor toolchain and its NEEDED/exports
are checked (`make check`). The target is **behaviour** equivalence, not byte
identity; every claim carries a verification level (runtime qemu difftest /
disassembly / build-only). Harness caveat on record: qemu-mipsel mis-executes
FP code in static binaries of this toolchain, so all difftests link
dynamically (14-scical-libs round 6).

| lib / app | state | audit C/F/U | audit 2026-12-15 | remaining blockers |
|---|---|---|---|---|
| librecorder.so.1 | done (28a); code identical (2026-12-23); 8 qemu scenarios stdout+syscall-identical (open-failure paths only: no /dev/dsp under qemu) | 3/0/4 (note 10) | 4 LOGIC deviations | worker threads need the product VM |
| libnmdesktopbase.so.1 | done (28b); shape-identical 26/26 | — | none found | QWS runtime |
| libnmturnon.so.1 | done (28c; rounds 1-4, note 11); 89/91 functions identical (2026-12-23) | 10/0/3 (+1 N/A) | gotoPlayCarton 2 LOGIC; 3 UNRESOLVED closed (code-identical) | QWS paint/state items |
| libnm.so.1 | builds, exports identical (29+, note 12); no placeholders left, 592 of 611 functions identical (2026-12-23) | 11/0/29 | 12 LOGIC (partial audit) | QWS/device for runtime |
| libmadplayer.so | done (note 13) | 10/0/12 (+2 build-level, 4 N/A) | wrapper is in player.c's TU (reproduced 2026-12-23, all of madplay and the wrapper identical) | thread paths + mode-1 need the product VM |
| libsciparser.so | done; difftests green; 59/62 functions identical (2026-12-23, note 14) | 16/6/0 | none; difftests re-run green | — |
| libscical.so | C level difftest fully green (18 cases x 2000 x 4 seeds); 296/313 functions identical (2026-12-23, note 14) | 14/2/11 | 4 medium + 3 low LOGIC (Qt side) | QWS/device; vendor-UB deviations kept |
| scical app | done (shim, note 14) | 1 N/A | `make check` imports FAIL (needs `<qglist.h>`) | device |
| rmanager | 11 classes + main reconstructed, links over vendor libs (note 15); 304/320 functions identical (2026-12-23) | 0/0/41 (+6 N/A) | many LOGIC (moc tables, file ops) | QWS/product Qt/device |
| VLE app | rich-text cluster + CTextEdit COMPLETE (note 16, rounds 8aa-8dZ); **the +36 secondary-vptr mystery SOLVED (8eB/§38dl — Qt 2.3.10 `QWidget : QObject, QPaintDevice`, standard MI)** + NK2SkinButton decoded + **MyToolBar (8eC) / NK2LineEdit (8eD) / VLPainter (8eE, COMPLETE 8eH) / NK2Widget (8eF) / NK2Window (8eG) reconstructed** + the {func,0} pair table = the member-fn-ptr constants (reproduced) + **the vendor vtable-encoding mystery SOLVED (8eF — vtables COMPLETE: locals baked raw, imports R_MIPS_REL32 loader-filled)** + **the NK2 framework bases COMPLETE** (NK2Dialog/Widget/Window; NK2Window never-instantiated — no ctor symbol) + **the FP arc trio + vlatan/vlatan2 done (8eH/§38dr — reachability CORRECTED post-8eH: the trio IS reachable — VLEDraw::Draw_ZLFDJ/Draw_ZLDDJ/makeFactImageSymbol call Pie/Arc; the original "dead code" claim was a scanner bug; the live-code FP quirks reproduced literally; the cfc1-dance = this toolchain's trunc.w.d macro — plain C casts compile instruction-identically)** + **vlColorLabel : QLabel + ColorPanelButton : QFrame + vlColorDialog : NK2Dialog done (8eI/§38ds + 8eJ/§38dt + 8eK/§38du — THE COLOUR-DIALOG FAMILY COMPLETE, LIVE; sizeof 236/200/248 verified by the ctor-call sites' operator new; the +92 mystery = QWidget::bg_col (probed member map); the family is crash-if-run §9c — slots zero + no reloc — stubbed + documented; the §9c setGeometry(x,y,20,20) intent reconstructed; the 1708 B dialog ctor fully decoded (the 30-colour grid @0x644330 + the preview QLabel whose bg_col IS the current-colour state + OK/Cancel tr("确定")/tr("取消") + QAccel Key_Enter); our vtable 528 B = the vendor's + the _ZThn168_ thunks confirm the iface MI structure; the label's mouseReleaseEvent WIRED (288 B vs 292)) + **NK2SkinButton's deferred trio done (8eL/§38dv — setIconSet: the three QIconSet::pixmap(Automatic, Mode) extractions (Normal/Active/Disabled → m_pmNormal/Pressed/State2) + repaintTitleBar if captionButton; pixmap(E_STATE)/pixmap(): the state selection — the member identities RESOLVED (widget_state&WState_Disabled ≡ !isEnabled() EXACT, QButton::buttonDown ≡ isDown() EXACT — both probed); the fallback .data/.clut check (QPixmap::data PROTECTED — offset cast) DEAD (the fallback never set); the 8eB stub polarity was REVERSED — the delay-slot decode authoritative; drawButton DECODED-SHAPED + deferred — size-to-fit + the parent-blend via QObject::parentObj@+12 + the buttonDown text offset + a NEW §9c disabled-setPen (crash-if-disabled); the clut paths/flag253/geometry scoped)** + **MyToolBar::setChildNo done (8eM/§38dw — 704 B vs 764; all the 8eC pending QGList items resolved: the autoDelete guard, the QGListIterator local-subclass pattern (protected ctor/get/operator++), the `new QObjectList` vptr-fixup shape, the no<0 clamp, the return = the child's final index, the vendor's temp-list leak reproduced literally)** + **NK2SkinButton COMPLETE (8eN/§38dx — drawButton implemented, 1628 B vs 1564: the clut paths (the SIZE path's vendor nonsense — w = (int)clut + 2·margin, an off-by-8 offsets bug — reproduced literally; the DRAW path — smoothScale + drawImage), flag253 = the bottom-edge line, flag254 = the border, the AlignCenter text with the isDown()*2 offset (the delay-slot sll — both paths), QStringData+12 = len (isEmpty EXACT), parentWidget ≡ parentObj EXACT, the fpos offset reads, the §9c disabled-setPen (0x647160) documented + skipped)** + **NK2MultiLineEdit done (8eO/§38dy — the dead-class finding: the two UNNAMED ctor bodies with NO callers — never instantiated; the ctor inline — no symbol, matching; sizeof(QMultiLineEdit) = 328 probed → m_flag328@+328; the five overrides = base + tail signal — all size-identical; paintEvent = the type-confused QTableView::paintEvent tail — stubbed (QMultiLineEdit has no paintEvent override + QTableView's is protected — the vendor's copy-paste bug); the vtable 680 B size-identical; the setOverwriteMode weak inline copy matched)**; the gate green every round; skeleton 672→885 T/W, vendor-only 1095→913. **UPDATE 2026-12-18 (rounds 8fL→8gBN)**: the VLECanvasView campaign (the create* family + THE MOUSE-INTERACTION PATH COMPLETE + THE SIMULATION CORE COMPLETE + the deal_* family) + the file-I/O arc (readDataList/saveDataList transcriptions) + the VLEDraw structure/redraw()/redrawFunGraph()/4 members REAL + the 2026-12-18 VLE AUDIT (§38lm, [../audit/README.md](../audit/README.md): the "dead colour slots" = Qt::black/Qt::red, main() now shows the window, findObject's walker strides + offsets, NK2 hide/done/enabledChange fixed) — vendor-only now 670 T/W; see the 16-vle.md entry + note 16's header. Strict sweep 2026-12-22 (branch lines compared): 1066/1291 T, 1431/1660 T+W (was 1074/1439, note 16 §113) | — | (post-audit work — note 16 §38dg onward) | the NK2 family COMPLETE (8eT-8eZ — the 2026-12-15 list here was stale); vendor-only 670 T/W (2026-12-18): VLEDraw 27 (the component Draw_* bodies + the drawZhuShi 4704-B leaf; PLUS the 11 stubbed redraw-called members + the ~38 Draw_two_obj-dispatch members to fill), VLECanvasView 9 (the create* tail), VLEMainWindow 34, the other classes 217 (VLEProgramWnd 24/VLEToolBox 20/VLEVariantWnd 20/VLKeyboardPanel 16/VLLineEdit 15/VLECurveWnd 15/VLEVariantEditWnd 15/VLEBaseAttr 13/VLStorage 13/VLECurveSetup 10/VLERelatedVarb 10/VLNoteEdit 9/VLEVariantItem 7), the vle* family 202, VLEVarbCurve 42, the free functions 35 (the file-crypt family vlEncrypt/vlDerypt/… + runcx + the vendor's hand-written trig family vlsqrt/vlasin/vltan2 included), NK2 1 (isSelected — dead) |
| VLO app | all classes written, first pass (note 44): strict link; `make check` NEEDED/RPATH identical, 9/10 vendor-only imports/exports (uncalled np1380 framework helpers); strict sweep 1353/1678 (framework 925/1003, VLO classes 428/675); VM pixel-identical to the vendor in the tested scenarios; host 64-bit check 0 errors | — | — | identity tuning of the VLO classes; the np1380 framework's uncalled helpers and function order; moc units |

## Building from a clean checkout (checked 2026-12-21)

`opie-vendor/include/qpe` (and the other include/ subdirectories) are symlinks into library/
that Opie's `$(OPIEDIR)/stamp-headers` rule (Rules.make) creates; they are not in git, as
upstream. Everything that includes libqpe headers (libnmui, libDictQueryClient, the dictionary
apps, ...) needs them: run that rule once, or
`cd include/qpe && ln -sf ../../library/*.h . && ln -sf ../../library/backend/*.h . && rm -f *_p.h`.
With that, a `git archive HEAD` export of noah-libs/ and noah-apps/ builds; libpcre, libmplayer,
libTTS, libnmui, libspeakword, libSysThread, libDictQuery{Server,Client}, libfreetype, cedict,
newecdic, gradedic, standingdic and ancientchi all build there with `make check` identical, and
cedict is byte-identical to the reference build. (libfreetype's headers were missing from git
until opie-vendor 022fe0198: the top-level include/ ignore rule hid them.)

## Commercial products in the firmware (2026-12-23)

Software of other companies that the vendor built in. We do not reconstruct it, and neither its code nor its data
belongs in our repositories. Whether the vendor had licences is not known.

| product | company | where | used for | how identified | what we do |
|---|---|---|---|---|---|
| 译星 Transtar | 中国软件与技术服务股份有限公司 (中软, CS&S) | inside `bin/translate`; data in `data/sxfy/dict` | the two translation engines | the help page names it; `TranstarNoh` in five data files | `make ENGINEDIR=<dir>` takes engines from elsewhere (notes 48) |
| AiSound 5 | 科大讯飞 iFlytek | `libTTS.so`; `libInterSound4.so` is another iFlytek library, no program names it | reading aloud | `IFLYTEK`, `ivTTS_*` | only the vendor's code around it is ours (notes 21) |
| handwriting recogniser | 汉王 Hanwang | `3rdParty/libchshw.so` | handwriting input method, pocketeng, NEStudy, neplayer | directory `hanwanglib` | the vendor's copy is linked, `LIBCHSHW=` (notes 43) |
| XIP Flash | 广州市百飞计算机科技有限公司 (Xiptech / Xipos Technology) | `libplayer.so` | Flash movies: neplayer, flash, konqueror | `XIPTECH Player`, `www.xiptech.com` | the vendor's copy is linked (notes 58) |
| HiFont MiniType fonts 汉风宋体, 汉风直黑体 | HiFont System Corp. | `qt-2.3.10/lib/fonts/*.mtf` | screen text | copyright text in the files | only conversion scripts (notes 18) |
| DMC document filters, HYF viewer | Antenna House and its subsidiary 北京红樱枫软件 (HYF Software) | `bin/office` (诺亚office) | viewer for Word, Excel, PowerPoint, PDF | 28 of 48 function names of the DMC HTML Filter known from the Cisco Talos reports (TALOS-2016-0207 to TALOS-2017-0292), none in other programs; `hyfviewer`, `HYFPainter`. No copyright text | not reconstructed |

The PC port is to use replacements for these.

Also not ours to publish: the dictionary data (朗文 Longman and others), textbooks and articles, and the three
pre-rendered SimSun sizes (`simsun_*.qpf`, a commercial font).

Not commercial, but under licences that forbid commercial use: Snes9x (`bin/sfcplayer`) and probably the old
MAME (`bin/mame`, version not checked). Not reconstructed; the port is to use current versions.

The programs not yet reconstructed have not been checked one by one: look for bought-in parts before starting one.

## Reconstruction list: vendor libraries the reconstructed programs still need (2026-12-21)

Transitive NEEDED closure (plus strings for dlopen) of the reconstructed apps (cedict, newecdic,
engspirit, rmanager, VLE, SciCal) and of every noah-libs library, checked against the rootfs.

| library | size | needed by | state |
|---|---|---|---|
| libqte.so.2, libqpe.so.1, libopiecore2.so.1 | | all | reconstructed (qt-2.3.10, opie-vendor); strict sweep 2026-12-22 (branch lines compared): libqte 11559/11600 (2026-12-23, local functions included, notes 05), libopiecore2 729/752 (libopiemm2 180/182, libopiepim2 1122/1151) exports identical; libqpe 1836/1897 (vendor-path build 1850) |
| libnm, libnmdesktopbase, libnmturnon, librecorder, libmadplayer, libscical, libsciparser | | VLE, SciCal, newecdic, ... | reconstructed (notes 10-14); our builds still lack the vendor RPATH |
| libSysThread | 6 KB | dictionary apps | done (notes 21) |
| libspeakword.so | 9 KB | 19 binaries (dictionary apps, engspirit, libreadafter, libCaptureWord, libStudyEngine) | done with residuals (notes 21): C, 15/17 exported identical, function order/.bss layout/section addresses identical, VM-checked |
| libDictQueryServer.so | 19 KB | 25 dictionary apps | done (notes 21): 23/23 exported identical, `make check` identical, every allocated section identical except two swapped weak QCString destructors; VM harness identical |
| libDictQueryClient.so | 38 KB | 32 programs (the dictionaries, ebook, AVTeach, ...) and 3 libraries (libStudyEngine, libTxtView, libimport_captureword) | done (notes 21): 32/32 exported identical, `make check` identical, every allocated section identical; VM harness identical |
| libCaptureWord.so | 39 KB | the dictionary apps | done with residual (notes 21): 36/37 exported identical, `make check` identical, .rodata identical; showWordDetail differs in the place of some blocks and in registers; VM harness identical (repeated 2026-12-23) |
| libDictSetup.so | 46 KB | the dictionary apps | done (notes 21): 34/34 exported identical, `make check` identical, every allocated section identical; VM harness identical |
| libreadafter.so | 16 KB | 10 dictionary apps | done with residuals (notes 21): 59/60 exported identical (`ReadAfter::event`: 10 lines; the vendor has no `return` before its last call), `make check` identical, function order differs; VM harness identical |
| libNMGui.so | 279 KB | dictionary apps | done with residuals (notes 21): Qt 2.3 qtextview/qrichtext renamed NMQ* + the vendor's word/image selection, AutoScreen; built without -fPIC; 329/338 functions identical, `make check` identical, .rodata identical; VM harness output identical |
| libdictDataParser.so | 210 KB | the dictionary apps (through ParseFactory and the parser classes) | done with residuals (notes 21): 208/210 exported identical (2026-12-23, strict sweep), `make check` identical, every section the vendor's size, .data and .data.rel.ro identical; residuals 2 and 8 lines, instruction order; all 1,049,664 entries of the firmware's dictionaries parse identically (qemu-user), dptest identical |
| cipher library (tqcrypt: book-text cipher, registration checks; static, linked into the apps) | 16 KB per app | HandBookcase, ChineseSearch, WikipediaSearch, read, WDJK, GDK, grammar; also libprecise.so | done for HandBookcase (notes 41): C in noah-apps/nk2public/src (tqcrypt.c, tqkey.c), compiled with GCC 3.3.1 like the vendor's: identical but for registers in build_tq_regcode_prog and buildRecode (2026-12-23) |
| libbtsoft.so | 1.1 MB | HandBookcase, ChineseSearch, WikipediaSearch, WDJK, GDK, libqview, libtutorship | done with residuals (notes 46): 2056/2130 exported identical, all data symbols equal, `make check` identical; needs CLucene 0.9.10 (CLUCENE=<dir>) |
| libTxtView.so | 212 KB | HandBookcase, ChineseSearch, WikipediaSearch | done, 2 functions with residuals (notes 21): `make check` identical; 339/341 exported functions identical, unexported 36/43; the two largest residuals (drawScreen, indexBetween2Point) equal under emulation on 20000 random cases each; mixed per-object -fPIC (txtview.o without); VM: 76 screenshots per run identical but the clock and the text cursor (paging, full screen, Find, options, bookmarks, selection, capture word, translate) |
| libNMCommonWidget.so | 150 KB | the dictionary apps | done with residuals (notes 21): 261/269 exported identical, `make check` identical, every section the vendor's size but .text (0x10 short); VM harness identical |
| libNMPhoneticEdit.so | 33 KB | userdic | done (notes 53): 45/45 exported identical, `make check` identical, every loaded section byte-identical but the size of one imported symbol; VM run with userdic equal |
| libStudyEngine.so | 175 KB | 13 dictionary apps | done with residuals (notes 21): 252/254 exported identical, 27/27 local, `make check` identical, every section the vendor's size but .text (0x20 short); VM harness identical (repeated 2026-12-23) |
| libDictEngine.so | 333 KB | dictionary apps, engspirit | done with residuals (notes 21): C, 480/534 functions identical (static ones included), `make check` identical, .data identical; the other 54 checked on all paths (40 by an equivalence checker, 17 by reading); qemu-user harness identical (chs, ct, nmd and most of lmec on synthetic files only); short VM run equal to the vendor (with an earlier build, 442 identical) |
| libTTS.so | 467 KB | dictionary apps | glue layer done with residuals (notes 21): C, 73/82 glue functions identical, `make check` identical, .rodata/.data identical; links the vendor engine from a renamed copy (ENGINE=vendor) or a failing stub (ENGINE=none); VM: engine calls and PCM identical to the vendor library. The iFlytek AiSound 5.0.4 engine stays vendor (to be replaced by an open-source TTS later; contracts in notes 21) |
| libnmui.so.1 | 252 KB | 56 binaries NEED it, 33 import it (VLE, VLC, photo, audio, ebook, libide, libdms, ...); rmanager, engspirit, SciCal only load it | done with residuals (notes 22): 254/263 exports identical (2026-12-22, branches compared), `make check` identical; the 9 rest behaviour-equivalent (emu.py); VM identical (VLE, rmanager, photo); VLE/rmanager link byte-identically against it |
| **libmplayer.so** | 5.7 MB | engspirit (dlopen; intro movie), vainteract, libAbstractLayer | **done with residuals** (notes 25): MPlayer 1.0rc1 + bundled FFmpeg + the reconstructed vendor layer; 1154/1214 exported functions identical (2026-12-22, branches compared; was 1157), `make check` identical; residue = register allocation in a few functions (four longer in the vendor build) and the order of 9 of mplayer.o's 110 functions (which also orders its strings); qemu-user harness and VM behaviour identical. Keeps the vendor's SIGTERM invalid-free bug (notes 17) |
| libbluestorm.so.1, libtheme.so.1 (plugins) | 29 KB, 197 KB | qpe and every Qt app (window decoration, style) | done with layout residue (notes 40): 21/21 and 184/185 functions identical, `make -f np1501.mk check` identical; only function order differs; VM screenshots (bluestorm and blackstorm themes) identical to the vendor plugins apart from the clock |
| libnmdesktop.so.1 (plugins/nmdesktop) | 229 KB | qpe (the desktop; dlopened by Launcher::newDesktop) | done with residuals (notes 42): 363/373 functions identical, `make check` identical, .data identical; register/block-layout residue in 10 functions (DesktopBar 2, NSDIconAreaView 8); VM scenario 29/32 screenshots identical to the vendor (3 timing) |
| helpbrowser (bin) | 56 KB | every Qt app through libqpe (title-bar "?" and F11 -> Global::execute), NEStudy, neplayer, nss, pocketeng | done (notes 06, 27z-add141): upstream Opie helpbrowser minus the tool bar, menus and bookmarks, plus Escape-to-close and hideInputMethod; 58/58 exported functions identical, `make -f np1501.mk check` identical, .rodata/.data identical, stripped file differs in 1 byte (an import's st_size from the libqte linked against); VM screenshots identical to the vendor binary |
| libimemodule.so.1, libtouch-pinyin.so.1, libtouch-wubi.so.1, libtouch-bushou.so.1, libtouch-gupinyin.so.1, libtouch-bihua.so.1, libtouch-japan.so.1, libtouch-korea.so.1 (plugins/nminputmethod), libkeymode.so.1, libnmime_pinyin.so.1, libnmime_wubi.so.1, libnmime_bushou.so.1, libnmime_gupinyin.so.1, libnmime_bihua.so.1, libnmime_japan.so.1, libnmime_korea.so.1 | 40 KB, 93 KB, 90 KB, 90 KB, 90 KB, 85 KB, 89 KB, 86 KB, 35 KB, 12 KB, 7 KB, 8 KB, 8 KB, 7 KB, 7 KB, 7 KB | qpe (input methods; libimemodule is dlopened by Launcher::createIMEGUI) | done with residuals (notes 43): 23/25, 79/92, 78/92, 81/93, 76/89, 77/89, 77/89, 78/91, 39/42 functions identical and the engines' qemu-user harnesses identical; `make check` identical apart from export sizes; VM pinyin, wubi, bushou, gupinyin, bihua, japan and korea input pixel-identical to the vendor stack. The other 6 plugins in progress; libchshw (Hanwang handwriting engine) stays vendor pending a decision |
| libNETEngine.so, libNETEngine_EC.so, libNETEngine_CE.so | 3 KB, 59 KB, 52 KB | prodic (专业词典) | done with residual (notes 21): C -O0 -g, one directory with helper objects shared by EC and CE (reusable by libDictEngine); EC 42/43 and CE 45/46 functions identical (2026-12-22, branches compared), `make check` identical, every allocated section identical except one instruction: unzip_mixedstring (`bne` operands swapped, same result); libNETEngine.so every section identical; qemu-user and VM harness output identical to the vendor libraries (EC on 计算机.dic, CE on synthetic files: no CE dictionary exists in the rootfs) |
| libpcre.so | 170 KB | 56 binaries (all dictionary apps, engspirit, libDictEngine, libspeakword) | done (notes 23): unmodified upstream PCRE 6.3, all allocated sections byte-identical, VM-checked |
| libfreetype.so.6 | 524 KB | all Qt apps (via libqte) | done with residuals (notes 24): upstream FreeType 2.1.10 + reconstructed `minitype` driver; behaviour identical (qemu-user harness, VM); 25/34 driver functions byte-identical, 2 a branch's operand order only, 1 registers only, 6 not identical (emu.py-checked; 2026-12-22) |
| libjpeg.so.62, libz.so.1 (1.2.3) | | libqte, libfreetype | rootfs open-source base libraries, not vendor code; rebuild from upstream only if wanted |
| glibc 2.3.6 (libc, libm, libpthread, libdl, libcrypt, ld.so.1), libstdc++.so.6, libgcc_s.so.1 | | all | toolchain runtime; out of scope |

Most recent rounds (2026-12-15, note 14): **round 7** took libsciparser to
UNRESOLVED 0 (UI-globals types/meanings verified against the vendor symbol
sizes and use sites; the intopost unmatched-`)` vendor SIGSEGV decoded and
runtime-verified via qemu -strace: implicit '(' sentinel popped, then an
uncounted empty-stack loop until malloc returns NULL in push). **Round 8**
verified the GetButtonImage branch tree against the disassembly (one icon
fixed: button-4 sci non-decimal uses pic_degree_btn_.png for both alt states)
and traced the NK2SimpleCal ctor's unset +0xc8 to the GetButtonImage speaker
icon read.

## Status (opie round 27z, 2026-12-14)

> **[Audit 2026-12-15] This block is stale.** It stops at 27z-add20, while note 06 runs to
> 27z-add118. Several items below were done later, so they are no longer "blocked" or "next":
> - ChargeWidget was reconstructed at add52 and NMQUSBMsgBox at add51.
> - apmTimeout was rewritten at add50; usbChange (add53) and powerChange (add54) were
>   reconstructed.
> - The Launcher core was reconstructed at add43, and server.pro was restructured at add45
>   (DT_NEEDED 15/15).
> - Runtime differential tests in the product VM ran at add106-110, and the tree-library swaps
>   at add114-118.
>
> For the current bin/qpe state, read note 06 from 27z-add21 onward. The audit did **not** check
> the bin/qpe classes against the disassembly. The untracked `opie-vendor/bin/qpe` artifact
> predates launcher commits 92e1be979 and 54282561e.
- **CORRECTION (06 27z-add20) — the 5 np1000 ServerApplication methods are LARGE;
  earlier "DECODED/RE COMPLETE" was first-pass only.** dynsym sizes: np1100_
  Shutdown 252B (**FULLY DECODED**: `QCopEnvelope("QPE/System","NP1000_shutdown
  (int)"); e<<1;` — a slot), apmTimeout 1512B, setListenModel(bool) 3196B,
  reloadNp1000_light 2240B, powerChange(QString&) 4048B, usbChange(QString&)
  5880B (~17KB). All 6 now mapped at string/skeleton level via new
  **scripts/qpe-strings.py**: apmTimeout = battery state machine over 4 file-
  scope .bss statics (@0x4d3940-0x4d394c: byte flag + 3 counters vs 13/11/13) +
  thresholds this[144]/[148]; 3 NMMessageDialog::information(0,QString,3000,220,
  124) w/ GBK texts "电池电量低,请及时充电!"/"充电完成!" + OpenLEDLight_One(-1);
  auto-shutdown = puts(" shutdown ")→singleShot(3000,this,"np1100_Shutdown()")→
  processPID("neplayer"). setListenModel = Config apm/Battery/AC + 8 writeEntry +
  4 QCop (setBacklight/setScreenSaverInterval) + iTmpLightOff/iTmpDim/SaveBattery
  Config printfs. reloadNp1000_light = Config Light/Brightness/Contrast →
  GenuineIntel::setNp1000Brightness/Contrast. powerChange = poweroff/suspend/
  resume → JZ4740 shell (noah_net_power_manager.sh, rmmod g_file_storage/jz4740_
  udc, /proc/jz/rtc, /proc/jz/amp, /proc/sys/pm/suspend) + calls setListenModel.
  usbChange = CABLE-ADD/POWER-ADD/POWER-REMOVE → np1000 **U盘模式** dialog "您想
  进入U盘模式? 是/否" + killall emulators (nflash/sfcplayer/gbcplayer/nesplayer/
  mame…) + umount + modprobe g_file_storage file=/dev/ssfdc1,/dev/mmcblk0 +
  vfat cp936 mount. Full control-flow RE (≈15KB) = the big remaining front;
  powerChange/usbChange depend on vendor classes (NMQUSBMsgBox not recon'd;
  ChargeWidget multi-vptr blocked). NEXT: implement np1100_Shutdown (build-green),
  then RE+impl apmTimeout, then the 4 large methods.
- **Round 27z — bin/qpe BUILD GREEN again + NMQPowerOff done + layout
  mystery.** The nm* link (27y) had silently left bin/qpe **unlinkable** (the
  mkspec has NO --as-needed, so -lnm/-lnmturnon force-linked and libnmturnon's
  undefined Mp3 symbols dangled). Fixed the chain: libnmturnon → 6 Mp3 fns →
  **libmadplayer** (vendor lib, self-contained: NEEDED only libm+libc) →
  -lmadplayer; libmadplayer → pthread_create/sem_* → **libpthread** (this
  glibc: sem_* in libpthread, librt empty) → -lpthread. Both match vendor
  NEEDED exactly (libmadplayer.so has no SONAME → NEEDED entry literally
  "libmadplayer.so"). **NMQPowerOff reconstructed+wired+links** (full-screen
  power-off QDialog: poweroff.png via qpeDir(), showFullScreen, QTimer
  start(3000), timeout = stop + 5-cmd np1000 deferred power-off via
  printf("#%s#\n")+system helper; eventFilter=FALSE; hide=unresolved tail-
  call). **BatteryStatus DONE** (opie-vendor 315f16b60): adapted from the
  IN-TREE core/applets/batteryapplet (the vendor merged it; method set
  matches exactly), fixed 2 extra-qualification errors gcc 4.1.2 rejects,
  wired into server.pro; build+compare verified (vendor UpdateBatteryStatus
  calls inst/model/getProcApmStatusIpaq; tree's series() is inline→model(),
  odevice.h:245 — a match). bin/qpe 1155021 B. **LAYOUT FINDING (refined)**:
  **sizeof(QDialog)=172** (ChargeWidget's 2nd vptr sits at 172 == right
  after its QDialog base == STANDARD MI). So ChargeWidget/BatteryStatus use
  the normal `primary + secondary@sizeof(primary)` pattern — but the NMQ*
  power dialogs (NMQPowerOff/NMQShutDown, QDialog/QWidget-primary, same
  QDialog ctor at a0=this+0) put their 2nd vptr at offset **36**, NOT 172:
  a hard vendor-internal contradiction (overlapping subobjects, not
  producible by standard C++) → UNRESOLVED, needs vendor source (RE-FINE).
  QObject=36B; QTimer id@36. ChargeWidget = vendor SINGLETON (instance()
  lazily new; ctor QDialog+setFixedSize+resetQpeLaunchTime). **BatteryMeter
  DONE** (opie-vendor c5c74fd59): it is a **QObject controller, NOT the
  tree's BatteryMeter:QWidget** (vendor rewrote it; tree source is not a
  reference) — 10s startTimer→timerEvent(*m_status=PowerStatusManager::
  readStatus()), 1s QTimer→onlineTimeout(fopen /proc/jz/udc + strstr
  "INSERT" → updateBatteryIcon), updateBatteryIcon maps batteryStatus()→
  icon (High→4/Low→3/VeryLow→2/Critical→1/NotPresent→0/Np1000Ac→5) + emits
  the **setBatteryIcon(int) SIGNAL** (UI connects + renders battery<N>.png);
  m_status = cached PowerStatus (the 24B ctor object). bin/qpe 1161093 B.
  libnmturnon also refs Global::Np1000_restartScreenSaver/Global::terminate/
  objectDict (vendor np1000 additions, ld-resolved — verify definition site
  for Launcher RE). **ChargeWidget RE'd** (structure + layout): vendor
  SINGLETON (instance()/self, lazily new ChargeWidget(0,0,0)); ctor QDialog
  base + setFixedSize + resetQpeLaunchTime; 8 methods; vtable secondary@106
  (offset-to-top −36) declares virtual updateStatus()/showBattery(). BUT its
  ctor stores FOUR vptrs ([0]+[172]=primary, [184]+[196]=a 2nd vtable base)
  — inconsistent with the vtable + standard C++ MI. **SYSTEMATIC finding**:
  the vendor np1000 widgets (NMQ*, ChargeWidget) ALL carry non-standard
  multi-vptr layouts (secondaries at 36/172/184/196 that don't match their
  primary bases) — a recurring byte-exactness RE-FINE barrier; BatteryStatus
  (QFrame) + BatteryMeter (QObject) are the clean single-inheritance ones.
  ChargeWidget method-body SEMANTICS decoded (resetQpeLaunchTime=
  QDateTime::currentDateTime; updateStatus=/proc/jz/udc+INSERT+readStatus+
  elapsed-since-launch+system("reboot"); showBattery=QCop QPE/System
  setScreenSaverInterval(int)+updateStatus+QTimer+repaint) but its
  reconstruction is BLOCKED on the multi-vptr layout (member layout unknown)
  — same wall as NMQ*. **STRATEGIC PIVOT**: the widget front has hit the
  vendor-layout wall; the high-value remaining work is the classes that
  DON'T depend on those layouts. **ServerApplication is TREE-BASED /
  ADAPTABLE** (NOT full RE — corrected): the in-tree serverapp.{h,cpp}
  already has apmTimeout/shutdown/shutdown(Type)/systemMessage (systemMessage
  already handles the QCop setScreenSaverInterval ChargeWidget broadcasts);
  the vendor's = tree's + np1000 deltas — apmTimeout swaps QMessageBox→
  **NMMessageDialog::information(QWidget*,QString,int,int,int)×3** (vendor
  apmTimeout 0x466690 is 1512B ≫ the tree's ~40 lines → extra np1000 power
  logic, RE the body before adapting) + 5 vendor-only methods
  (np1100_Shutdown/powerChange/reloadNp1000_light/setListenModel/usbChange).
  **np1000 power-event methods DECODED** (06 27z-add17): np1100_Shutdown =
  QCop **QPE/System NP1000_shutdown(int)** — the *exact* message NMQShutDown::
  hide() emits, tying the reconstructed NMQShutDown dialog to the np1100
  auto-shutdown as ONE flow; powerChange(QString) matches "poweroff",
  usbChange(QString) matches "CABLE-ADD" (QPE power/USB event handlers).
  **apmTimeout np1000 additions DECODED** (06 27z-add15): the 3 battery
  warnings use **Chinese i18n texts** (np1000 = Chinese-market device; tree's
  English tr() texts NOT reusable) each followed by **Global::OpenLEDLight_
  One**; critical-battery → **OProcess::processPID("neplayer")** (kill the
  media player) + **QTimer::singleShot(3000, np1100_Shutdown())** = graceful
  auto-shutdown (np1100_Shutdown is one of the 5 methods — apmTimeout calls
  it). NMMessageDialog surface matches recon nm/nmmessagedialog.h. The **Launcher
  core** (52 methods; createGUI/makeVisible/systemMessage/newDesktop/
  initStatusIcon structurally decoded) remains FULL RE (genuinely different
  codebase). server.pro restructure follows (needs the tab UI excluded first).
  (06 round 27z.)
- **Round 27y — bin/qpe RECONSTRUCTION underway** (build+compare loop
  proven). **NMQShutDown** (1st vendor class) reconstructed + wired into the
  qpe build + verified vs vendor (ctor call-order matched after an
  installEventFilter-order fix): ctor (QLabel m_label@168 + QTimer +
  countdown=10), timeout (10-step countdown-scale renderer), hide (QCop
  NP1000_shutdown(int)), eventFilter (eats QEvent 2-7). **nm\* libs linked**
  (vendor libnm + libnmturnon copied in + -lnm -lnmturnon; --as-needed so
  NEEDED lands as users appear). **NMQPowerOff** ctor decoded (QDialog
  full-screen power-off: qpeDir()+poweroff.png + QLabel + QTimer +
  showFullScreen). **KEY CORRECTION**: NMMessageDialog::information×3 live in
  **ServerApplication::apmTimeout**, NOT NMQPowerOff. Still ahead: NMQPowerOff
  execAutoStart/timeout, ServerApplication (+5 np1000), ChargeWidget/
  BatteryStatus/BatteryMeter, Launcher.cpp (52 methods), server.pro restructure
  (drop opieui2/opiesecurity2/libcrypt, add nm*/pthread/dl). MULTI-WEEK
  marathon; byte-exact ceiling uncertain (codegen residual). (06 round 27y.)
- **Round 27y — bin/qpe RE STARTED.** Built the RE toolchain + target spec:
  **scripts/qpe-resolve.py** (resolves stripped-binary GOT-slot calls via
  .MIPS.stubs→.dynsym) + full vendor catalog (465 T / 813 U syms; 33-class
  profile). Vendor-only classes to RE+write: **NMQPowerOff/NMQShutDown**
  (QWidget power dialogs), **ChargeWidget**, **BatteryStatus/BatteryMeter**
  (merged from the batteryapplet into qpe). np1000 mods: **Launcher +19**
  methods (procBatteryValue/procWifi*/procFirstStartUsb/checkSdStatus/
  createIMEGUI/status-icon/alarm-clock…), **ServerApplication +5**
  (np1100_Shutdown/powerChange/reloadNp1000_light/setListenModel/usbChange),
  RunningAppBar taskChanged. nm* import surface decoded (NMMessageDialog/
  NMTurnonDisplay — headers to reconstruct; enum values unknown). Excluded
  from vendor build: FTP/rsync/InputMethods/QProcess/PackageHandler + the
  ENTIRE tab UI (LauncherView/TabWidget/IconView/Item/TabBar/ThumbReceiver).
  **createGUI decoded** (0x448078): vendor launcher = RunningAppBar +
  BatteryMeter + newDesktop×2 + 4 QCopChannels + status icon, NO tabs.
  SCALE: MAJOR multi-session RE (≥ libqpe), byte-exact payoff uncertain.
  (06 round 27y.)
- **Round 27x — bin/qpe baseline BUILDS, but the pin is the WRONG base
  (feasibility verdict).** The 27t/27u "snapshot inconsistent, can't build"
  blocker is RESOLVED: the pin's core/launcher is bit-rotted (several .h
  older than their .cpp from different code versions). Repairs (baseline,
  NOT vendor-faithful): transferserver.h ← 8a4e2a265 (the upstream fix; its
  .cpp is whitespace-identical to the pin's), runningappbar.h reconstructed
  to match the pin's .cpp (1.1.1.x lineage: appList/selectedAppIndex, drop
  AppMonitor+undefined slots), inputmethods.cpp ← 8f3ab70b6 (g++4.1 fix),
  server.pro +`-lfreetype` (vendor links freetype directly; copied vendor's
  libfreetype.so.6.3.8 into qt-2.3.10/lib). qmake GOTCHA: system qmake is
  Qt6 (corrupts Makefile) — use opie-vendor/qmake/qmake + QMAKESPEC=<abs>/
  mkspecs/qws/linux-mips-g++ + PLATFORM=x86-linux (baked into .moc/.obj
  rules) + pre-created .obj/.moc dirs. **bin/qpe builds** (962564 B
  stripped). BUT the vendor qpe is a DIFFERENT launcher: NEEDED drops
  opieui2/opiesecurity2/libcrypt + adds nm*/pthread/dl; vendor-only 97 T
  syms (ChargeWidget/BatteryMeter/BatteryStatus np1000 battery UI,
  NMQShutDown/NMQPowerOff nm* power, Launcher mods — all absent from-tree),
  ours-only 478 (FTP server, opieui2/sec2 code); +322 KB; vendor RunningAppBar
  has vendor-only taskChanged + QObject* ctor; vendor EXCLUDES the FTP server
  entirely + has 0 SyncAuthentication. **Verdict: bin/qpe byte-exact = RE
  the ENTIRE vendor core/launcher from the stripped binary (no source
  baseline) — a MAJOR multi-session front, ≥ libqpe's effort. libqpe (the
  stated goal) remains COMPLETE.** A working baseline exists if ever
  pursued. (06 round 27x.)
- **libqpe.so.1.5.0 rebuild: v-only 0 / l-only 3 / size-diff 55 /
  same-size 2042** (round 26e start: ~99 sz-diff → 55 now; 27c full
  rebuild corrected a stale-.o baseline 60→57). File size 1720596
  vendor vs ~1923242 ours (+202646 — .rodata/.got layout,
  convergence-phase). **[Audit 2026-12-15: re-measured 0/3/56/2041,
  file 1,923,258.** The extra size-diff is getNp1000BattryPower (+20),
  which comes from the deliberate behaviour fix in 71a782252 (27z-add113).
  The audit verified that fix against vendor 0xe8958-0xe8a74.]
- **[Audit 2026-12-15] libqpe is not free of source-level differences.**
  A callee sweep over all 1,899 common functions (27n covered only the
  size-diff ones) found:
  - a **LOGIC bug**: `NMQMainWindow::event` (library/nmqmainwindow.cpp:25)
    calls `QWidget::event`, but the vendor calls `QMainWindow::event`;
  - paint source levers: the vendor keeps the 2nd QPainter/QPixmap/QImage
    alive to the end of the function and builds the path with
    `qpeDir()+"…"`, which likely explains the +48 residual;
  - const-overload bindings in getDesktopBackgroupMode/Pixmap;
  - AppLnk::pixmap default-construct + assign;
  - an AlarmServer file-local helper.

  See ../audit/2026-12-15/qt-opie.md. gp: vendor constant 0x1D4730, ours shifts per
  rebuild (27v: 0x1D38F0; 27w: 0x1D3BA0) — derive per fn
  lui_imm+addiu_imm+funcaddr (round 26h — vendor build root
  /home/np1500/source discovered; ±4 rounding differences normal).
- **Round 27v-27w — paint FULLY CONVERGED (the last genuine vendor
  rewrite). The "blocked zero-slot" was never blocked:**
  - **Zero-slot pen-color RESOLVED (27v)** — it was **Qt::white**
    (`_ZN2Qt5whiteE`, a `QColor&` static member of class Qt → the
    toolchain's imported-reference GOT double-indirection
    `lw v0,GOT[ref]; lw a1,0(v0)`). 27r's "anomaly" (slot 0x1CCEBC =
    QPalette::setColor stub) was a **gp-off-by-0x100 error**; the true
    slot 0x1CCDBC is a clean zero-slot. PROOF: vendor
    ImageEdit::setPixmap (`buffer.fill(white)`) loads the SAME slot;
    our build already reproduces the pattern (0x78958 vs vendor
    0x78818). No qemu/device-loader story needed — the static-0 is just
    the imported-data placeholder; codegen is complete without it.
  - **Title block converged (27v)** — `titlePen = Qt::white` (QPen
    (white,0,SolidLine) via implicit converting ctor, qpen.h:53 defaults;
    both branches, gcc merges) replaces `cg.color(HighlightedText/
    Text)`; brush roles unchanged (Highlight=12/Background=10);
    **drawArea(Title) REMOVED** (vendor paint has ONLY Border+TitleText
    drawArea calls — the image pipeline replaces the title area).
  - **Strip cascade RESOLVED (27w)** — the "scattered 15-case cascade =
    codegen variance" verdict FALSIFIED: it's a SOURCE-FORM difference.
    gcc 4.1.2 -O2 does NOT unroll a constant-trip loop w/ a virtual call
    (both loop forms tested → rotated loop). The vendor's 17-call-site
    cascade (k=1 `blez` inline, k=2 `slti 2`/bnez inline, k=3-15
    `slti K`/beqz→scattered blocks) = **15 explicit `if(npbuttons>=K)`
    calls** (standalone-verified: blez/slti+bnez/slti+beqz chain +
    scattered blocks; .s slt-imm assembles to slti = vendor encoding).
  - **Result: paint −552 → +48 B** (2912 vs vendor 2864; insns 728 vs
    716; 17 np1000PaintButton + 2 paintButton sites = EXACT vendor
    match). Remaining paint residual = 8B frame delta (sp−488 v −480)
    cascading sp offsets + regalloc (s1/s2/s4 v s2/s0/s5) + image-pipeline
    temp offsets — gcc allocator/scheduler state (same class as parked
    families; 27n-verified no source lever).
- **Round 27j-27n**: **setFileTypeToApp CONVERGED-target (27k)** — REAL
  vendor source diff found via a NEW method: call-multiset comparison +
  EXACT GOT-slot resolution (opdis `=0x...` -> nm), which catches
  const-vs-non-const overload bindings the semantic-diff noise filter
  HIDES (it normalizes slot offsets). Vendor setFileTypeToApp calls the
  CONST readEntryDirect (1-arg form — only overload with a
  `=QString::null` default; const impl is a thin wrapper delegating to
  non-const); ours bound non-const via the explicit 2-arg form. Fixed to
  `readEntryDirect(*tp)`; verified post-rebuild it now calls const
  out-of-line like the vendor (size-neutral; residual −8 is a block
  coin-flip). **AppLnk cluster DECISIVELY classified (27j)** — full
  call-multiset (ex new/delete) IDENTICAL across C1/C2(QString),
  C1(AppLnk const&), operator=, AppLnkPrivate ctor; updateCatList
  diff = cleanup-inlining placement (vendor inlines ~QString×2+detach+
  the `mCatList<<label` append, we call out-of-line). Pure inlining
  variance; retired the "ctors may hide real diffs" concern. **paint
  −1620 FULLY DECODED (27l/27m)** — the np1000 title-bar render:
  `qpeDir()+"pics/np1000/system/title/title_bar_bg.png"` → QImage →
  `smoothScale(320, titleHeight-metric)` → QPixmap::convertFromImage →
  2nd QPainter + a 15-case NMTBI virtual-dispatch strip (dead at runtime,
  corrupted inherits strings) → `drawPixmap(0,−titleHeight,…)`; title
  font switched from QApplication::font() to `QFont("noah",16,Normal,
  FALSE)`. Both strings READABLE; the `=0x0` slots are imported
  QString::shared_null (cleanup-only, not a render blocker). **region
  −1320 PARKED (27l)** — call-multiset identical, codegen in a 13.5KB
  fn. **Parked-family sweep (27n)** — batch call-multiset across all
  ~40 remaining size-diff fns: **0 real diffs**, confirming codegen/
  inlining variance; setFileTypeToApp was the LAST hidden real diff.
  **libqpe is now converged EXCEPT paint** (last genuine vendor rewrite,
  fully specced, reconstruction deferred as a focused session).
- **Round 27g-27i**: AppLnk cluster SURVEYED (27g) — data model
  confirmed complete (mOrgType@48..d@84, sizeof 88); dtors +
  isPreloaded show vendor inlines the QStringList/QValueList destroy
  loops + QGArray dtor while we call derefAndDelete out-of-line;
  C1/C2 asymmetry (C1(QString) −404 vs C2 +764, opposite directions)
  => gcc C1/C2 inlining state, not source; cluster dominated by
  template-cleanup-inlining variance (ctors may hide real diffs —
  per-fn source comparison pending). Small-residual survey (27h) —
  exappDir −8 = regalloc coin-flip (extra s2 save/restore); confirms
  the ±4..−16 smalls are gcc coin-flips, not source (except vendor-
  region customs like the ctor font). l-only 3 identified (27i) —
  inlinepics qembed_findImage + local-static dummy + guard (resource.cpp
  load_image); cosmetic dynsym diff, deferred to convergence phase.
- **Round 27b-27f**: MimeType::extension CONVERGED (27b — named-local
  extensions() temp); **STALE-.o TRAP found + full rebuild (27c)** —
  library/.obj had .o older-than-source from reverted experiments, so
  make skipped them; the DayItemMonth family was already vendor-exact
  (stale artifacts) while loadFile −200/Contact(QMap) −212/QMap::insert
  −12 were MASKED. **Process rule: rm .obj + full make before every
  cmp.** QMap-inline-chain family DECODED+PARKED (27d — loadFile's
  mystery QMap = Record::setUid→UidGen::store→QMap<int,bool>::insert
  header-inline chain; vendor expands the 3-arg insert at both
  insertSingle sites, we tail-merge; our OWN TUs instantiate
  QMap<int,QString>::insert differently — event/task 0x4d4 vs contact
  0x740, identical preprocessed source — gcc template-body inlining is
  TU-dependent; vendor's kept variant 0x4e0 is a 4th). **QPEApplication
  ctor CONVERGED (27e)** — vendor hardcodes QFont("unifont",16,Normal,
  FALSE,Unicode) via the 5-arg CharSet overload + NAMED QFont local
  (stack-slot temp + out-of-line ~QFont) instead of config
  d->fontFamily/fontSize; C1/C2 0xfc0 exact. Mediums parked (27e/27f):
  editEvent −40, drawTitle −48, drawButton −40, getDiskSize −40,
  Process::exec −12, Task(QMap) +12, AppLnk::pixmap −36, TrieList::equal
  +64 — all codegen-state (block placement / regalloc / inlining),
  source structurally exact.
- Rounds 26-27a closures (size+semantic exact via diff-fn-sem noise
  filter unless noted): QPEManager::eventFilter vendor rewrite (26/26c,
  residual −8 parked as scheduling noise — same class as
  ConfigCache::removeLru −8); power cluster (26g: getStatus −796→−20
  parked, getNp1000BattryPower 0); AppLnkPrivate ctor (26j); AppLnk
  mOrgType vendor copies (26k/26p); ConfigPrivate in-class + Config
  cluster + **entire config.cpp TU converged** (26l-26o — ordering
  fingerprint, flags exonerated); Global::languageList QPELANG
  customization (26q); Global::invoke busy(QString) (26r);
  TimerReceiverObject::timerEvent exitCharge() (26s);
  raiseAppropriateWindow 3 vendor customizations (26t); applyStyle
  FontSize=16 (26u); **systemMessage setVolume GuiServer guard (26w —
  vendor has 12 type() calls vs 11)**; **Np1000_mmc_fat_check decoded
  as QString-returning static member + getSdSize(d&) CONVERGED (26x)**;
  **tryQuit CONVERGED (26y — vendor deleted the activeModalWidget
  early-out)**; hasSd selection restructured to vendor !=0-chain (+8
  parked); **getSdSize/getUsrDiskSize(QString&) CONVERGED (26z —
  vendor computes the MB division into f20/f21 BEFORE the QString
  temp: bind division to locals td/fd)**.
- Np1000 cluster findings (26x/26y): mmc_fat_check = `QString
  Global::Np1000_mmc_fat_check()` (return type unmangled → natural
  symbol; bin/qpe imports it). Vendor C1-constructs the result at the
  sret and **falls off the end without a final return** (unconstructed
  result on pX<0 / pX==1&&p5==0 paths — caller reads stack garbage;
  reproduced by omitting the return, gcc warns). Selection tail:
  !=0-chain p1..p4, pX>=2 → pX-string, pX==1&&p5 → p5-string, else
  nothing; all-zero → /dev/mmcblk0. hasSd uses the SAME shape.
  getSdSize(d&): `QString disk = Np1000_mmc_fat_check();` (NRV — no
  default construction, matching vendor).
- PARKED (gcc codegen coin-flips, source structurally exact): mmc_fat
  +96 (tree-ch loop-header-copying duplicates the check block for the
  goto; constant hoisting → sret spill; DS-fill artifacts — proven via
  -fdump-tree-all that t45.ch does the copy; -fno-tree-ch/-Os share
  the check but change layout), hasSd +8 (return-block polarity /
  separate-len-block / cold-path carrier; stale-s0 quirk returns count
  instead of 0 when x null — rare case), labels +28 (inlined
  QMapIterator::inc() tail merge via a1 vs duplication; 4 source
  variants identical), QPEManager::eventFilter −8, removeLru −8.
- Remaining vendor rewrites (06 backlog) — RESOLVED through 27n:
  **AppLnk cluster (~13 fn) CLOSED (27j)** — call-multiset (ex
  new/delete) IDENTICAL across C1/C2(QString), C1(AppLnk const&),
  operator=, AppLnkPrivate ctor; updateCatListFromArray diff = cleanup-
  inlining placement only. Pure inlining variance, no source lever;
  the "ctors may hide real diffs" concern is RETIRED. **paint −1620
  DECODED (27l/27m)** — np1000 title-bar render (title_bar_bg.png image
  pipeline + 2nd QPainter + 15-case NMTBI strip + "noah" font); the LAST
  genuine libqpe vendor rewrite; reconstruction = focused build-and-diff
  session (NMTBI switch has scattered control-flow; byte-exact also gated
  by codegen-state variance). **region −1320 PARKED (27l)** — call-
  multiset identical, codegen in a 13.5KB fn. **27n sweep** — all ~40
  remaining size-diff fns call-multiset-IDENTICAL (0 real diffs). DONE
  since 27a: MimeType::extension (27b), QPEApplication ctor −16×2 (27e),
  DayItemMonth family (27c), setFileTypeToApp readEntryDirect const
  binding (27k). PARKED codegen-state (source structurally exact,
  27n-verified): getDiskSize −40, TrieList::equal +64, drawTitle −48,
  editEvent −40, drawButton −40, Process::exec −12, Task(QMap) +12,
  drawArea +12, getStatus −20, exappDir −8, mmc_fat +96, hasSd +8,
  labels +28, + the ±4..−16 smalls (coin-flips).
- **ABI/RE findings added this stretch**: member function with
  CLASS-TYPE return: a0 = hidden sret, a1 = this, a2+ = args (proven
  with abitest.cpp — decodes the 3-arg QValueList::append call in
  labels()). QStringData = {count@0, unicode@4, ascii@8, len@12};
  unicode() = d?d->unicode:&QChar::null; length() = d->len inline.
  QValueListPrivate<T> = 12 B {ref,node,nodes}; QValueListNode =
  {next,prev,data}; QMapNode data@16. Doubles: t/(1024*1024) folds to
  mul-by-reciprocal; vendor may compute it before the QString temp
  (callee-saved f20/f21 + prologue swc1). tree-ch ("loop header
  copying", -O2 on / -Os off) duplicates multi-predecessor-PHI blocks
  — expect check-block duplication at -O2 for goto-into-loop shapes.
- Tooling: diff-fn-sem.py semantic fn diff + the noise filter
  (normalize gp/sp offsets→N, idx→idxN, addiu/li imms→N; remainder =
  real) — used for every convergence claim this stretch. opdis.py
  annotates vendor GOT slots (static values); zero slots = imported
  data/reference placeholders (27v: the paint "zero-slot pen-color"
  was Qt::white — statically 0, resolved by source identity, NOT a
  runtime-fill mystery). gp = lui_imm+addiu_imm+funcaddr (t9 = callee
  addr at entry). readelf in mipseltools-gcc412-lnx26 is OLD (no
  --dyn-syms; use nm -D). Standalone .o/.s experiment loop (30 s) +
  mini .so link for diffing uncommitted sources (27w: proved gcc
  won't unroll the strip loop, explicit calls needed).
- Git: opie-vendor@5c98a722e (vendor-mods ledger; rounds through 27w;
  detached HEAD as before), np1501@5954d61 (notes rounds 26e-27w,
  reports, scripts), qt-2.3.10@852947c (ime45), qt-2.3.10-mt@dd5695f.
  Nothing pushed. **[Audit 2026-12-15: stale.** The heads at the audit
  were opie-vendor@8ce8a3e16 (branch `noah-libs-work`), np1501@e96a62f,
  qt-2.3.10@6aea536 and qt-2.3.10-mt@dd5695f. The MT tree does **not**
  include 6aea536 (qt_vendor_reserved bool), and the MT artifact predates
  it. Use `git log` for current heads.] **[2026-12-18: the MT tree now has
  6aea536/32f01b3/34f37c5 cherry-picked (qt-2.3.10-mt@0d0a0b0) and libqte-mt
  is rebuilt: size-diff 73 → 72, same-size 13652 → 13653.]**

### Qt phase (done — through round mt1)
- **libqte.so.2.3.10 rebuild: 6,342,115 B = vendor file size EXACT**
  - symbol diff: vendor-only 99 / local-only 99 / size-diff **69** /
    same-size **13,558** (99.5%)
  - libqte-mt.so.2.3.10 rebuild (qt-2.3.10-mt tree): 6,369,600 B vs
    vendor 6,369,248 (Δ +352); mt1: v/l-only 100/100, size-diff **73**,
    same-size **13,652** (99.5%)
  - ALL remaining size-diffs call-verified (callcmp2 + jalrscan2): ZERO
    semantic call deltas left [audit 2026-12-15: this holds for the
    size-diff functions only. A full cmp-callseq sweep found 18 libqte
    functions with differing callees, including same-size real source
    differences: QVNCServer/newMouseHandler use printf/puts vs qDebug;
    updateSize/popupMenuItemHeight call `QIconSet::pixmap(Size,Mode)`;
    validateAndSet calls maxLength vs maxMark (uninspected)] — they are gcc layout/regalloc/tail-dup
    coin-flips (inlined QMap/QGList/QGlyphTree monsters dominate:
    setExtensionType +156, paintCell was +156 → fixed, balance +104,
    sendMouseEvent +64 wake-dup, ...). Parked for byte-exact phase.
- RE rounds through **ime45** (05 has the full log): ime38-45 alone made
  EXACT: QWSManager handlers (handleMove removed), QFrame::drawFrame
  (StyledPanel concentric-rect loop), QPopupMenu::mouseReleaseEvent
  (tryMenuBar removed), QSharedMemoryManager ctors + internal_free
  (PAGE_SIZE=4096), fillQueue (Focus get_focus removed + prepend→append,
  instruction-identical), QTable::paintFocus (colorGroup foreground),
  qcopReceive ×2 (by-value QDataStream) [audit 2026-12-15: call-matched only, NOT exact; −40 B
  residual each, as note 05 says], QMultiLineEdit::paintCell
  (word-wrap arrow removed, instruction-identical).

## Constraints (user)
- NO Noahedu/vendor source exists locally or on NAS (only Ingenic generic
  examples) — all vendor RE from binaries (Ghidra + build-and-diff loop).
  (xLab archives add vendor *headers* from an EARLIER device — helpful,
  not authoritative for np1500/1501 codegen.)
- Toolchain rebuilt natively on x86_64 (done; prebuilt stays codegen ground truth).
- All code changes recorded in git repos; never push. Commit footer names the model that
  produced the change: `Generated with AI assistance: <model name> (model: <provider-id>/<model-id>)`
  (the fixed Qwen4 footer previously quoted here was wrong for later commits).
- JZ4740 = XBurst MIPS32**R1** + MXU (NOT R2; mainline kernel info wrong).

## Plan (current)
1. ~~fingerprint vendor libqte → qconfig/flags~~ DONE (04)
2. ~~native toolchain~~ DONE (03); prebuilt = codegen ground truth (validated
   by 99.5% symbol match); A/B native-vs-prebuilt flags: still open, moot
3. ~~clean Qt build + iterate to symbol-level match~~ DONE to 99.5%
   (05; size-diff 69 non-MT / 73 MT, all call-verified codegen)
4. ~~IME group + doKey + remaining file groups~~ DONE (rounds ime1–45, 05/08)
5. **opie libs + qpe** (06): fork pinned @589bf9e74 window (opie-vendor
   tree); libs all built (libqpe.so.1.5.0 + opie2 family, versions/
   NEEDED/SONAME exact); libqpe vendor RE **DONE through 27w**: v-only 0 /
   size-diff 55 / same 2042 [now 56/2041 after the 27z-add113 behaviour fix;
   audit 2026-12-15 found the NMQMainWindow::event LOGIC bug and paint
   source levers, so "no source-fixable diffs remain" no longer holds]; rounds 26-27n converged eventFilter,
   Config TU, Np1000 cluster, languageList/invoke/timerEvent/raise-
   AppropriateWindow/applyStyle/systemMessage, MimeType::extension,
   QPEApplication ctor (unifont font), setFileTypeToApp (const
   readEntryDirect binding). AppLnk cluster CLOSED (27j, inlining
   variance). **paint FULLY CONVERGED (27v-27w)** — the last genuine
   rewrite: zero-slot pen-color was Qt::white (27v), title block
   (white pen + no drawArea(Title)) + strip cascade (15 explicit gated
   calls, NOT codegen variance) reconstructed; paint −552→+48 B,
   17+2 call sites exact; residual = 8B frame delta + regalloc + temp
   offsets (allocator state, no source lever). region −1320 + all ~40
   other size-diffs 27n-swept to codegen/inlining variance (0 real
   diffs). **libqpe effectively converged** (55 sz-diff all codegen-
   state; no source-fixable diffs remain). **bin/qpe (27x)**: baseline
   now BUILDS (pin core/launcher bit-rot repaired — transferserver.h
   ←8a4e2a265, runningappbar.h reconstructed, inputmethods ←8f3ab70b6,
   server.pro +freetype), BUT the pin is the WRONG base: vendor qpe is a
   different launcher (drops FTP+opieui2/opiesecurity2, adds nm*/np1000
   battery+power UI; vendor-only 97 vs ours-only 478 T syms; +322 KB).
   bin/qpe byte-exact = RE the entire vendor core/launcher from the
   stripped binary (no source baseline) — MAJOR multi-session front,
   ≥ libqpe's effort. A working baseline exists if pursued (06 27x).
   **27y: IN PROGRESS** — build+compare loop proven; NMQShutDown
   reconstructed + wired; nm* libs linked; NMQPowerOff ctor decoded
   (see Status above). (06 27y.) [Stale: bin/qpe has progressed to
   27z-add118; see note 06.]
6. libqte-mt: build+validate DONE (mt0/mt1); remaining MT-unique diffs
   (insertSubstitution +224 etc.) parked with the codegen set
7. byte-exact libqte+mt (layout, strings, DWARF surgery, mirror paths,
   cgraph convergence)
8. document non-reproducible vendor-only apps
9. **noah-libs reconstruction** (notes 10-15): all vendor-only libraries
   and apps rebuilt as source at behaviour level — DONE for every target
   (status table above). Remaining per-item work is tracked by the
   approximation audits: product-VM runs (librecorder/libmadplayer threads),
   a QWS/product-Qt runtime and the device (libnm/libnmturnon/rmanager
   paint, layouts, GUI bodies), plus the calculator window-size question
   (14-scical-libs "Window size" section).
10. **Fix the LOGIC deviations from the 2026-12-15 audit** (../audit/README.md
   "Findings"). They are recorded but not fixed. Then re-audit the parts the audit
   did not cover: bin/qpe classes, the libnm NMStyle/dialog classes, NK2SimpleCalImpl,
   the rmanager non-NMFileView classes, and libmad/libid3tag vs upstream.

## Outside resources

Vendor files that are not in the repositories (firmware, root file systems, disk images, archives) come from the
noah-repo workspace: `assets/firmware/<model>/`, `assets/rootfs/<model>/`, `assets/images/<model>/`, list in
`catalogue/store.md`, clones in `repos/`. What is missing there is asked for in the noah-repo session. No address of a
private server goes into notes, scripts or commit messages.

The history was rewritten on 2026-12-23 and 2026-12-24. Commit IDs of this repository in the notes were updated; IDs
found elsewhere from before that are void.
