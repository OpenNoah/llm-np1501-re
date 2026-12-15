/*
 * Differential harness for librecorder.so.1 (vendor vs reconstruction).
 *
 * Build (MIPS, uses the NP1501 toolchain):
 *   mipsel-linux-gcc -O0 -o harness harness.c -ldl
 * Run under qemu-user; the library path is argv[1], the scenario is argv[2]:
 *   qemu-mipsel -strace -L <toolchain> -E LD_LIBRARY_PATH=<libdir> ./harness <lib.so> <scenario> <workdir>
 *
 * Each scenario prints its results to stdout. Library threads are given time to finish
 * with usleep(), so output order is deterministic. Syscalls are compared by run-test.sh.
 */
#include <dlfcn.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef int (*fn_int_void)(void);
typedef int (*fn_int_cstr)(const char *);
typedef unsigned int (*fn_uint_void)(void);
typedef unsigned int (*fn_uint_cstr)(const char *);
typedef int (*fn_int_cstr_int)(const char *, int);
typedef int (*fn_int_int)(int);
typedef void (*fn_void_uint)(unsigned int);
typedef void (*fn_void_float)(float);
typedef int (*fn_int_buf_int)(const void *, int);
typedef int (*fn_int_fd_ptr)(int, int *);

static void *lib;

#define LOAD(var, type, name)                                                    \
    do {                                                                         \
        var = (type)dlsym(lib, name);                                            \
        if (!(var)) {                                                            \
            printf("missing symbol %s\n", name);                                 \
            return 1;                                                            \
        }                                                                        \
    } while (0)

/* Little-endian WAV writer for the test files. */
static void put32(unsigned char *p, unsigned int v)
{
    p[0] = v & 0xff; p[1] = (v >> 8) & 0xff; p[2] = (v >> 16) & 0xff; p[3] = (v >> 24) & 0xff;
}

static void put16(unsigned char *p, unsigned int v)
{
    p[0] = v & 0xff; p[1] = (v >> 8) & 0xff;
}

/* Build a WAV image: kind 0 = canonical 44-byte, 1 = 56-byte with fact, 2 = stereo,
 * 3 = 8-bit mono, 4 = bad format (3), 5 = bad byte rate. Returns the length. */
static int make_wav(unsigned char *b, int kind, unsigned int data)
{
    unsigned int rate = 16000, channels = 1, bits = 16, align = 2, brate = 32000;
    int hdr_len = 44;

    if (kind == 2) { channels = 2; align = 4; brate = 64000; }
    if (kind == 3) { bits = 8; align = 1; brate = 16000; }
    if (kind == 5) { brate = 12345; }
    memcpy(b, "RIFF", 4); put32(b + 4, data + 36);
    memcpy(b + 8, "WAVE", 4);
    memcpy(b + 12, "fmt ", 4); put32(b + 16, 16);
    put16(b + 20, kind == 4 ? 3 : 1);
    put16(b + 22, channels); put32(b + 24, rate); put32(b + 28, brate);
    put16(b + 32, align); put16(b + 34, bits);
    if (kind == 1) {
        hdr_len = 56;
        memcpy(b + 36, "fact", 4); put32(b + 40, 4); put32(b + 44, data / align);
        memcpy(b + 48, "data", 4); put32(b + 52, data);
    } else {
        memcpy(b + 36, "data", 4); put32(b + 40, data);
    }
    {
        unsigned int i;
        for (i = 0; i < data; i++)
            b[hdr_len + i] = (unsigned char)(i * 7);
    }
    return hdr_len + (int)data;
}

static void write_file(const char *path, const unsigned char *b, int len)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        write(fd, b, len);
        close(fd);
    }
}

static int real_main(int argc, char **argv)
{
    static unsigned char wav[8192];
    char path[512];
    const char *scn;
    const char *dir;
    int len;
    fn_int_void fn_InitPlayWAV, fn_DestroyPlayWAV, fn_DestroyPlayWAVfast, fn_StopPlayWAV;
    fn_int_void fn_PausePlayWAV, fn_ContinuePlayWAV, fn_IsPlayWAVOnIdle, fn_wav_getCurTime_u;
    fn_int_void fn_wav_getCurTime, fn_InitRecordWAV, fn_StopRecordWAV, fn_PauseRecordWAV;
    fn_int_void fn_ContinueRecordWAV, fn_DestroyRecordWAV, fn_RecordgetRecTime_u;
    fn_uint_void fn_wav_getTotalTime, fn_RecordgetRecTime, fn_getVolume;
    fn_uint_cstr fn_getWavFileTime;
    fn_int_cstr_int fn_PlayWAVFile;
    fn_int_cstr fn_RecordWAVFile, fn_getRecordMaxTime;
    fn_int_buf_int fn_wav_set_filestream;
    fn_void_float fn_wav_seek;
    fn_void_uint fn_setVolume, fn_set_playwav_position;
    fn_int_fd_ptr fn_test_wavefile;
    fn_int_cstr_int fn_open_dsp;

    if (argc < 4) {
        fprintf(stderr, "usage: %s lib scenario workdir\n", argv[0]);
        return 2;
    }
    setvbuf(stdout, NULL, _IONBF, 0);
    lib = dlopen(argv[1], RTLD_NOW);
    if (!lib) {
        printf("dlopen failed: %s\n", dlerror());
        return 1;
    }
    scn = argv[2];
    dir = argv[3];

    LOAD(fn_InitPlayWAV, fn_int_void, "InitPlayWAV");
    LOAD(fn_DestroyPlayWAV, fn_int_void, "DestroyPlayWAV");
    LOAD(fn_DestroyPlayWAVfast, fn_int_void, "DestroyPlayWAVfast");
    LOAD(fn_StopPlayWAV, fn_int_void, "StopPlayWAV");
    LOAD(fn_PausePlayWAV, fn_int_void, "PausePlayWAV");
    LOAD(fn_ContinuePlayWAV, fn_int_void, "ContinuePlayWAV");
    LOAD(fn_IsPlayWAVOnIdle, fn_int_void, "IsPlayWAVOnIdle");
    LOAD(fn_wav_getCurTime, fn_int_void, "wav_getCurTime");
    LOAD(fn_wav_getTotalTime, fn_uint_void, "wav_getTotalTime");
    LOAD(fn_InitRecordWAV, fn_int_void, "InitRecordWAV");
    LOAD(fn_StopRecordWAV, fn_int_void, "StopRecordWAV");
    LOAD(fn_PauseRecordWAV, fn_int_void, "PauseRecordWAV");
    LOAD(fn_ContinueRecordWAV, fn_int_void, "ContinueRecordWAV");
    LOAD(fn_DestroyRecordWAV, fn_int_void, "DestroyRecordWAV");
    LOAD(fn_RecordgetRecTime, fn_uint_void, "RecordgetRecTime");
    LOAD(fn_getVolume, fn_uint_void, "getVolume");
    LOAD(fn_setVolume, fn_void_uint, "setVolume");
    LOAD(fn_getWavFileTime, fn_uint_cstr, "getWavFileTime");
    LOAD(fn_PlayWAVFile, fn_int_cstr_int, "PlayWAVFile");
    LOAD(fn_RecordWAVFile, fn_int_cstr, "RecordWAVFile");
    LOAD(fn_getRecordMaxTime, fn_int_cstr, "getRecordMaxTime");
    LOAD(fn_wav_set_filestream, fn_int_buf_int, "wav_set_filestream");
    LOAD(fn_wav_seek, fn_void_float, "wav_seek");
    LOAD(fn_set_playwav_position, fn_void_uint, "set_playwav_position");
    LOAD(fn_test_wavefile, fn_int_fd_ptr, "test_wavefile");
    LOAD(fn_open_dsp, fn_int_cstr_int, "open_dsp");

    if (!strcmp(scn, "wavfile")) {
        /* getWavFileTime and test_wavefile on a set of headers. */
        static const int kinds[] = { 0, 1, 2, 3, 4, 5 };
        unsigned int k;
        for (k = 0; k < sizeof(kinds) / sizeof(kinds[0]); k++) {
            unsigned int t;
            int fd;
            int hdr[16];
            int r;
            len = make_wav(wav, kinds[k], 32000);
            snprintf(path, sizeof(path), "%s/w%u.wav", dir, k);
            write_file(path, wav, len);
            t = fn_getWavFileTime(path);
            fd = open(path, O_RDONLY);
            memset(hdr, 0, sizeof(hdr));
            r = fn_test_wavefile(fd, hdr);
            close(fd);
            printf("kind %u: getWavFileTime=%u test_wavefile=%d hdr0=%08x\n", k, t, r, hdr[0]);
        }
        printf("missing: %u\n", fn_getWavFileTime("/nonexistent/x.wav"));
        printf("empty: %u\n", fn_getWavFileTime(dir));
        return 0;
    }

    if (!strcmp(scn, "mixer")) {
        fn_setVolume(0x33);
        printf("volume=%u\n", fn_getVolume());
        return 0;
    }

    if (!strcmp(scn, "statfs")) {
        /* free space changes between runs; print only whether it is non-zero */
        printf("statfs ok=%d\n", fn_getRecordMaxTime(dir) > 0);
        printf("statfs missing=%d\n", fn_getRecordMaxTime("/nonexistent") > 0);
        return 0;
    }

    if (!strcmp(scn, "playfile")) {
        make_wav(wav, 0, 16000);
        snprintf(path, sizeof(path), "%s/play.wav", dir);
        write_file(path, wav, 44 + 16000);
        printf("init=%d\n", fn_InitPlayWAV());
        printf("play=%d\n", fn_PlayWAVFile(path, 0));
        usleep(300000);
        printf("idle=%d total=%u cur=%d\n", fn_IsPlayWAVOnIdle(), fn_wav_getTotalTime(),
               fn_wav_getCurTime());
        fn_StopPlayWAV();
        usleep(200000);
        printf("pause=%d\n", fn_PausePlayWAV());
        printf("continue=%d\n", fn_ContinuePlayWAV());
        printf("destroyfast=%d\n", fn_DestroyPlayWAVfast());
        printf("destroy=%d\n", fn_DestroyPlayWAV());
        printf("idle_after=%d\n", fn_IsPlayWAVOnIdle());
        return 0;
    }

    if (!strcmp(scn, "playmem")) {
        len = make_wav(wav, 0, 4000);
        printf("init=%d\n", fn_InitPlayWAV());
        printf("stream=%d\n", fn_wav_set_filestream(wav, len));
        usleep(300000);
        printf("idle=%d\n", fn_IsPlayWAVOnIdle());
        return 0;
    }

    if (!strcmp(scn, "rec")) {
        snprintf(path, sizeof(path), "%s/rec.wav", dir);
        printf("init=%d\n", fn_InitRecordWAV());
        printf("rec=%d\n", fn_RecordWAVFile(path));
        usleep(300000);
        printf("pause=%d\n", fn_PauseRecordWAV());
        usleep(200000);
        printf("continue=%d\n", fn_ContinueRecordWAV());
        usleep(200000);
        printf("stop=%d\n", fn_StopRecordWAV());
        usleep(300000);
        printf("time=%u\n", fn_RecordgetRecTime());
        printf("destroy=%d\n", fn_DestroyRecordWAV());
        return 0;
    }

    if (!strcmp(scn, "seek")) {
        make_wav(wav, 0, 16000);
        snprintf(path, sizeof(path), "%s/seek.wav", dir);
        write_file(path, wav, 44 + 16000);
        printf("play=%d\n", fn_PlayWAVFile(path, 1));
        fn_wav_seek(0.5f);
        fn_set_playwav_position(3);
        usleep(300000);
        printf("idle=%d\n", fn_IsPlayWAVOnIdle());
        fn_StopPlayWAV();
        return 0;
    }

    if (!strcmp(scn, "opendsp")) {
        printf("dsp=%d\n", fn_open_dsp("/dev/dsp", 1));
        printf("none=%d\n", fn_open_dsp(NULL, 1));
        return 0;
    }

    printf("unknown scenario %s\n", scn);
    return 2;
}

/* qemu-user crashes in the library finalisers during exit() for both the vendor and the
 * reconstructed library, so the harness leaves with _exit() after flushing stdout. */
int main(int argc, char **argv)
{
    int rc = real_main(argc, argv);
    fflush(stdout);
    _exit(rc);
}
