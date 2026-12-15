/*
 * harness.c - differential harness for libmadplayer.so (vendor vs reconstruction).
 *
 * Usage: harness LIB SCENARIO WORKDIR MP3
 *
 * Scenarios:
 *   decode   madplayer() decodes MP3 to a WAVE file (default options; 3 s)
 *   seek     madplayer() with -s/-t: start at 2 s, play 3 s
 *   tags     madplayer() -T: reads the ID3 tags only (no output)
 *   wrapper  wrapper API calls that need no thread: InitMp3/DestroyMp3, the position
 *            queries without a player, StopMp3/PauseMp3Play/ContinueMp3Play idle results,
 *            IsMp3OnIdle, register_callback, reclaim_mem(0)
 *
 * Playback threads (playmp3, PlayMP3_File, PlayMP3_Buf, ...) are not run here: qemu-user
 * cannot create threads (clone returns EINVAL with this glibc), and the decode core is the
 * same code path as madplayer(). The harness prints only deterministic values.
 *
 * Built with the NP1501 MIPS toolchain; linked with -lpthread so pthread_create and sem_*
 * resolve in the global scope when the library is dlopen()ed.
 */
#define _GNU_SOURCE 1
#include <dlfcn.h>
#include <fcntl.h>
#include <stdarg.h>
#include <sys/ioctl.h>
#include <sys/soundcard.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

typedef int (*main_fn)(int, char **);

static void *lib;

/*
 * Fake OSS device for the buf scenario: the library's audio_oss backend opens /dev/dsp and
 * issues ioctls. qemu-user has no such device, so /dev/dsp is redirected to a regular file
 * in the run directory and every ioctl on it succeeds. The PCM written there is compared
 * between the vendor and the reconstruction.
 */
static char dsp_path[512];
static int dsp_fd = -1;

int open(char const *path, int flags, ...)
{
  int mode = 0;
  int (*real)(char const *, int, ...) = (int (*)(char const *, int, ...)) dlsym(RTLD_NEXT, "open");

  if (flags & O_CREAT) {
    va_list ap;
    va_start(ap, flags);
    mode = va_arg(ap, int);
    va_end(ap);
  }
  if (strcmp(path, "/dev/dsp") == 0 && dsp_path[0]) {
    dsp_fd = real(dsp_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    return dsp_fd;
  }
  return real(path, flags, mode);
}

int ioctl(int fd, unsigned long req, ...)
{
  va_list ap;
  void *arg;
  int (*real)(int, unsigned long, ...) = (int (*)(int, unsigned long, ...)) dlsym(RTLD_NEXT, "ioctl");

  va_start(ap, req);
  arg = va_arg(ap, void *);
  va_end(ap);
  if (fd >= 0 && fd == dsp_fd) {
    /* Answer the OSS ioctls like a driver: the format mask is 8- and 16-bit PCM (audio_oss
     * picks AFMT_S16 from it); the other requests succeed and keep their arguments. */
    if (req == SNDCTL_DSP_GETFMTS)
      *(int *) arg = AFMT_U8 | AFMT_S16_LE | AFMT_S16_BE;
    return 0;
  }
  return real(fd, req, arg);
}

static void *sym(char const *name)
{
  void *p = dlsym(lib, name);
  if (p == 0) {
    printf("missing %s: %s\n", name, dlerror());
    exit(2);
  }
  return p;
}

static void cb(int v)
{
  printf("callback %d\n", v);
}

int main(int argc, char **argv)
{
  char const *scn;
  char *dir;
  char out[512];
  char const *mp3 = 0;
  int r;

  if (argc < 5) {
    fprintf(stderr, "usage: %s LIB SCENARIO WORKDIR MP3\n", argv[0]);
    return 2;
  }

  lib = dlopen(argv[1], RTLD_NOW | RTLD_GLOBAL);
  if (lib == 0) {
    printf("dlopen: %s\n", dlerror());
    return 2;
  }

  scn = argv[2];
  dir = argv[3];
  mp3 = argv[4];

  if (strcmp(scn, "decode") == 0 || strcmp(scn, "seek") == 0) {
    main_fn madplayer = (main_fn) sym("madplayer");
    int (*InitMp3)(void) = sym("InitMp3");
    char *av[10];
    int n = 0;

    /* madplayer() posts the wrapper's hand-off semaphore after option parsing: create it. */
    if (InitMp3() != 1) {
      printf("InitMp3 failed\n");
      return 2;
    }

    snprintf(out, sizeof out, "%s/out-%s.wav", dir, scn);
    av[n++] = "madplayer";
    if (strcmp(scn, "seek") == 0) {
      av[n++] = "-s";
      av[n++] = "2";
      av[n++] = "-t";
      av[n++] = "3";
    }
    else {
      av[n++] = "-t";
      av[n++] = "3";
    }
    av[n++] = "-o";
    av[n] = malloc(sizeof out + 8);
    sprintf(av[n], "wave:%s", out);
    n++;
    av[n++] = (char *) mp3;
    av[n] = 0;

    r = madplayer(n, av);
    printf("madplayer %s returned %d\n", scn, r);
    return 0;
  }

  if (strcmp(scn, "tags") == 0) {
    main_fn madplayer = (main_fn) sym("madplayer");
    int (*InitMp3)(void) = sym("InitMp3");
    char *av[] = { "madplayer", "-T", 0, 0 };

    if (InitMp3() != 1) {
      printf("InitMp3 failed\n");
      return 2;
    }

    av[2] = (char *) mp3;
    r = madplayer(3, av);
    printf("madplayer tags returned %d\n", r);
    return 0;
  }

  if (strcmp(scn, "buf") == 0) {
    /* playMp3Buf() runs the playback body on this thread (no pthread_create): the
     * in-memory input reader (mode 2) is exercised. The output device is absent under
     * qemu, so the result is the decoder's error path; both sides must match. */
    int (*InitMp3)(void) = sym("InitMp3");
    int (*playMp3Buf)(unsigned char *, unsigned int, int, int, unsigned char) =
      sym("playMp3Buf");
    FILE *f = fopen(mp3, "rb");
    unsigned char *img;
    long len;

    if (f == 0) {
      printf("cannot open input\n");
      return 2;
    }
    fseek(f, 0, SEEK_END);
    len = ftell(f);
    rewind(f);
    img = malloc(len);
    if (img == 0 || fread(img, 1, len, f) != (size_t) len) {
      printf("cannot read input\n");
      return 2;
    }
    fclose(f);

    if (InitMp3() != 1) {
      printf("InitMp3 failed\n");
      return 2;
    }
    snprintf(dsp_path, sizeof dsp_path, "%s/dsp.raw", dir);
    r = playMp3Buf(img, len, 0, 30, 0);
    printf("playMp3Buf returned %d\n", r);
    return 0;
  }

  if (strcmp(scn, "wrapper") == 0) {
    int (*InitMp3)(void) = sym("InitMp3");
    int (*DestroyMp3)(void) = sym("DestroyMp3");
    int (*StopMp3)(void) = sym("StopMp3");
    int (*PauseMp3Play)(void) = sym("PauseMp3Play");
    int (*ContinueMp3Play)(void) = sym("ContinueMp3Play");
    int (*IsMp3OnIdle)(void) = sym("IsMp3OnIdle");
    int (*getCurTime)(void) = sym("getCurTime");
    int (*getTotalTime)(void) = sym("getTotalTime");
    void (*register_callback)(int, void (*)(int)) = sym("register_callback");
    int (*reclaim_mem)(int) = sym("reclaim_mem");
    void (*setPlayerPostion)(int) = sym("setPlayerPostion");

    printf("InitMp3 %d\n", InitMp3());
    printf("InitMp3 again %d\n", InitMp3());
    printf("IsMp3OnIdle %d\n", IsMp3OnIdle());
    printf("getCurTime %d\n", getCurTime());
    printf("getTotalTime %d\n", getTotalTime());
    printf("StopMp3 %d\n", StopMp3());
    printf("PauseMp3Play %d\n", PauseMp3Play());
    printf("ContinueMp3Play %d\n", ContinueMp3Play());
    register_callback(0, cb);
    register_callback(1, cb);
    setPlayerPostion(50);
    printf("reclaim_mem(0) %d\n", reclaim_mem(0));
    printf("DestroyMp3 %d\n", DestroyMp3());
    printf("InitMp3 after destroy %d\n", InitMp3());
    printf("DestroyMp3 %d\n", DestroyMp3());
    return 0;
  }

  fprintf(stderr, "unknown scenario %s\n", scn);
  return 2;
}
