

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/mman.h>
#include <linux/dma-heap.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm/drm_fourcc.h>

#define SOCK "/tmp/halium-virgl.sock"

#define OP_glp_set_output_dmabuf 0x8000
#define OP_glp_present           0x8001
#define OP_glClear               15
#define OP_glClearColor          16
#define EXPECTS_REPLY 0x1
#define HAS_FD        0x2

struct __attribute__((packed)) cmd_hdr  { uint16_t op, flags; uint32_t len; };
struct __attribute__((packed)) reply_hdr{ uint32_t status, len; };

static int dmaheap_alloc(uint64_t size)
{
    int h = open("/dev/dma_heap/system", O_RDWR);
    if (h < 0) { perror("open /dev/dma_heap/system"); exit(1); }
    struct dma_heap_allocation_data a = {
        .len = size, .fd_flags = O_RDWR | O_CLOEXEC,
    };
    if (ioctl(h, DMA_HEAP_IOCTL_ALLOC, &a) < 0) { perror("DMA_HEAP_ALLOC"); exit(1); }
    close(h);
    return a.fd;
}

static int connect_proxy(void)
{
    int s = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un sa = { .sun_family = AF_UNIX };
    strncpy(sa.sun_path, SOCK, sizeof(sa.sun_path) - 1);
    if (connect(s, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        perror("connect glproxy"); exit(1);
    }
    return s;
}

static void send_cmd(int s, uint16_t op, uint16_t flags,
                     const void *payload, uint32_t len, int fd)
{
    struct cmd_hdr h = { op, flags, len };
    struct iovec iov[2] = { { &h, sizeof(h) }, { (void *)payload, len } };
    char cbuf[CMSG_SPACE(sizeof(int))];
    struct msghdr m = {
        .msg_iov = iov, .msg_iovlen = len ? 2 : 1,
        .msg_control = (fd >= 0) ? cbuf : NULL,
        .msg_controllen = (fd >= 0) ? sizeof(cbuf) : 0,
    };
    if (fd >= 0) {
        struct cmsghdr *c = CMSG_FIRSTHDR(&m);
        c->cmsg_level = SOL_SOCKET; c->cmsg_type = SCM_RIGHTS;
        c->cmsg_len = CMSG_LEN(sizeof(int));
        memcpy(CMSG_DATA(c), &fd, sizeof(int));
    }
    if (sendmsg(s, &m, MSG_NOSIGNAL) < 0) { perror("sendmsg"); exit(1); }
}

static int recv_rc(int s)
{
    struct reply_hdr r;
    if (recv(s, &r, sizeof(r), MSG_WAITALL) != sizeof(r)) {
        perror("recv reply hdr"); exit(1);
    }
    int32_t rc = -1;
    if (r.len) recv(s, &rc, r.len, MSG_WAITALL);
    return rc;
}

int main(void)
{

    int drm = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    if (drm < 0) { perror("open card0"); return 1; }
    if (drmSetMaster(drm) < 0) {
        fprintf(stderr, "drmSetMaster failed (%s) — kill any other holders "
                "(modetest/wcomp/weston) and retry.\n", strerror(errno));
        return 1;
    }
    drmModeRes *res = drmModeGetResources(drm);
    if (!res) { perror("drmModeGetResources"); return 1; }

    drmModeConnector *conn = NULL;
    for (int i = 0; i < res->count_connectors; i++) {
        drmModeConnector *c = drmModeGetConnector(drm, res->connectors[i]);
        if (c && c->connection == DRM_MODE_CONNECTED && c->count_modes > 0) {
            conn = c; break;
        }
        if (c) drmModeFreeConnector(c);
    }
    if (!conn) { fprintf(stderr, "no connected connector\n"); return 1; }
    drmModeModeInfo mode = conn->modes[0];

    drmModeEncoder *enc = drmModeGetEncoder(drm, conn->encoder_id);
    uint32_t crtc_id = enc ? enc->crtc_id : res->crtcs[0];
    fprintf(stderr, "panel: connector=%u crtc=%u %ux%u@%u\n",
            conn->connector_id, crtc_id,
            mode.hdisplay, mode.vdisplay, mode.vrefresh);

    uint32_t W = mode.hdisplay, H = mode.vdisplay;
    uint32_t stride = W * 4;
    uint64_t size = (uint64_t)stride * H;
    uint32_t fourcc = DRM_FORMAT_ABGR8888;

    int dmafd = dmaheap_alloc(size);
    fprintf(stderr, "dmabuf: fd=%d size=%lu\n", dmafd, (unsigned long)size);


    int sock = connect_proxy();
    struct __attribute__((packed)) {
        uint32_t width, height, stride, fourcc;
    } so_args = { W, H, stride, fourcc };
    send_cmd(sock, OP_glp_set_output_dmabuf, EXPECTS_REPLY | HAS_FD,
             &so_args, sizeof(so_args), dmafd);
    fprintf(stderr, "set_output rc=%d\n", recv_rc(sock));


    float color[4] = { 1.0f, 0.4f, 0.0f, 1.0f };
    send_cmd(sock, OP_glClearColor, 0, color, sizeof(color), -1);
    uint32_t mask = 0x4000;
    send_cmd(sock, OP_glClear, 0, &mask, sizeof(mask), -1);
    send_cmd(sock, OP_glp_present, EXPECTS_REPLY, NULL, 0, -1);
    fprintf(stderr, "present rc=%d\n", recv_rc(sock));
    close(sock);


    uint32_t handle = 0;
    if (drmPrimeFDToHandle(drm, dmafd, &handle) < 0) {
        perror("drmPrimeFDToHandle"); return 1;
    }
    uint32_t handles[4] = { handle }, pitches[4] = { stride }, offsets[4] = { 0 };
    uint32_t fb = 0;
    if (drmModeAddFB2(drm, W, H, fourcc, handles, pitches, offsets, &fb, 0) < 0) {
        perror("drmModeAddFB2"); return 1;
    }
    if (drmModeSetCrtc(drm, crtc_id, fb, 0, 0,
                       &conn->connector_id, 1, &mode) < 0) {
        perror("drmModeSetCrtc"); return 1;
    }
    fprintf(stderr, "scanout: fb=%u — orange should be visible. sleeping 5s.\n", fb);
    sleep(5);

    drmModeRmFB(drm, fb);
    drmModeFreeConnector(conn);
    drmModeFreeResources(res);
    drmDropMaster(drm);
    close(drm);
    return 0;
}
