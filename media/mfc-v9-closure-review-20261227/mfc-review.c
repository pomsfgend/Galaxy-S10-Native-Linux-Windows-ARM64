// SPDX-License-Identifier: GPL-2.0-only
// Review-only wrapper for the unmodified pinned GPL source. No probing unrelated devices.
#define main s10_mfc_reference_main
#include "s10-mfc-test.c"
#undef main
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/resource.h>
static int checked_sysname(const char *path, const char *card, dev_t *devno)
{
    struct stat st; char syspath[96], name[96];
    if (stat(path, &st) || !S_ISCHR(st.st_mode)) return 0;
    snprintf(syspath, sizeof(syspath), "/sys/dev/char/%u:%u/name",
             major(st.st_rdev), minor(st.st_rdev));
    FILE *f = fopen(syspath, "r");
    if (!f) return 0;
    int ok = fgets(name, sizeof(name), f) != NULL;
    fclose(f);
    if (!ok) return 0;
    name[strcspn(name, "\r\n")]=0;
    *devno = st.st_rdev;
    return !strcmp(name, card);
}
static int expected_mfc(const char *path, const char *card)
{
    struct v4l2_capability cap = {0};
    struct stat st; dev_t devno;
    if (!checked_sysname(path, card, &devno)) {
        fprintf(stderr,"%s: wrong/missing sysfs identity, not opened\n",path);
        return -1;
    }
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) { perror(path); return -1; }
    int ok = fstat(fd, &st) == 0 && S_ISCHR(st.st_mode) && st.st_rdev == devno &&
             xioctl(fd, VIDIOC_QUERYCAP, &cap) == 0 &&
             strncmp((const char *)cap.card, card, sizeof(cap.card)) == 0;
    close(fd);
    uint32_t caps = cap.capabilities & V4L2_CAP_DEVICE_CAPS ? cap.device_caps : cap.capabilities;
    const uint32_t need = V4L2_CAP_VIDEO_M2M_MPLANE | V4L2_CAP_STREAMING;
    if (!ok || (caps & need) != need) {
        fprintf(stderr, "%s: wrong card or missing streaming/M2M capabilities for %s\n",path,card);
        return -1;
    }
    return 0;
}
int main(int argc, char **argv)
{
    if (argc != 4 || (strcmp(argv[1], "smoke") && strcmp(argv[1], "full"))) {
        fputs("Usage: mfc-review {smoke|full} VERIFIED_DEC_NODE VERIFIED_ENC_NODE\n",stderr);
        return 2;
    }
    int smoke = !strcmp(argv[1], "smoke");
    struct rlimit lim = {smoke ? (256ULL<<20) : (1536ULL<<20), smoke ? (256ULL<<20) : (1536ULL<<20)};
    if (setrlimit(RLIMIT_AS, &lim) != 0) { perror("setrlimit"); return 4; }
    alarm(smoke ? 45 : 180);
    if (expected_mfc(argv[2], "s5p-mfc-dec") ||
        expected_mfc(argv[3], "s5p-mfc-enc")) return 3;
    if (!strcmp(argv[1], "smoke"))
        return run_codec_case(argv[3], argv[2], V4L2_PIX_FMT_H264,
                              "H264-smoke", 128, 128, 4, 0) ? 1 : 0;
    char *args[] = {argv[0], argv[2], argv[3], NULL};
    return s10_mfc_reference_main(3,args);
}
