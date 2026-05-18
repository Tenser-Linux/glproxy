#include "server.h"
#include "glproxy_proto.h"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <time.h>

static int read_all(int fd, void *buf, size_t n)
{
    char *p = buf;
    while (n) {
        ssize_t r = recv(fd, p, n, 0);
        if (r == 0) return 0;
        if (r < 0) { if (errno == EINTR) continue; return -1; }
        p += r; n -= r;
    }
    return 1;
}


static ssize_t recv_with_fd(int sock, void *buf, size_t cap, int *fd_out)
{
    char cbuf[CMSG_SPACE(sizeof(int))];
    struct iovec iov = { .iov_base = buf, .iov_len = cap };
    struct msghdr m = {
        .msg_iov = &iov, .msg_iovlen = 1,
        .msg_control = cbuf, .msg_controllen = sizeof(cbuf),
    };
    *fd_out = -1;
    ssize_t r;
    do { r = recvmsg(sock, &m, 0); } while (r < 0 && errno == EINTR);
    if (r <= 0) return r;
    for (struct cmsghdr *c = CMSG_FIRSTHDR(&m); c; c = CMSG_NXTHDR(&m, c)) {
        if (c->cmsg_level == SOL_SOCKET && c->cmsg_type == SCM_RIGHTS) {
            *fd_out = *(int *)CMSG_DATA(c);
        }
    }
    return r;
}

static void send_all(int fd, const void *buf, size_t n)
{
    const char *p = buf;
    while (n) {
        ssize_t w = send(fd, p, n, MSG_NOSIGNAL);
        if (w <= 0) { perror("glproxy-srv: send"); return; }
        p += w; n -= w;
    }
}


#define SERVE_BUF_SZ (64u * 1024u * 1024u)


static int g_idle_fps     = 5;
static int g_idle_after   = 4;
static int g_active_fps   = 120;


static int env_int(const char *name, int dflt) {
    const char *v = getenv(name);
    if (!v || !*v) return dflt;
    int x = atoi(v);
    return (x > 0) ? x : dflt;
}

static void throttle_init_once(void) {
    static int done = 0;
    if (done) return;
    done = 1;
    g_idle_fps   = env_int("GLP_IDLE_FPS",   g_idle_fps);
    g_idle_after = env_int("GLP_IDLE_AFTER", g_idle_after);
    g_active_fps = env_int("GLP_ACTIVE_FPS", g_active_fps);
    fprintf(stderr,
            "glproxy-srv: throttle idle=%dfps after=%d active=%dfps\n",
            g_idle_fps, g_idle_after, g_active_fps);
}


static int is_bookkeeping_op(uint16_t op) {
    switch (op) {

    case OP_glReadPixels:
    case OP_glFinish:
    case OP_glBindBuffer:
        return 1;
    default:


        return 0;
    }
}

static uint64_t now_ns(void) {
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
}

static void sleep_until_ns(uint64_t target) {
    uint64_t now = now_ns();
    if (target <= now) return;
    uint64_t delta = target - now;
    struct timespec ts = {
        .tv_sec  = (time_t)(delta / 1000000000ull),
        .tv_nsec = (long)  (delta % 1000000000ull),
    };
    while (nanosleep(&ts, &ts) == -1 && errno == EINTR) {  }
}

static void serve(int fd)
{
    throttle_init_once();


    char *buf       = malloc(SERVE_BUF_SZ);
    char *reply_buf = malloc(SERVE_BUF_SZ);
    if (!buf || !reply_buf) {
        fprintf(stderr, "glproxy-srv: serve: OOM allocating per-client bufs\n");
        free(buf); free(reply_buf);
        return;
    }


    int      activity_since_present = 0;
    int      idle_streak            = 0;
    uint64_t last_readback_ns       = 0;

    for (;;) {
        struct glp_cmd_hdr h;
        int fd_in = -1;
        ssize_t got = recv_with_fd(fd, &h, sizeof(h), &fd_in);
        if (got == 0) { fprintf(stderr, "glproxy-srv: client closed\n"); break; }
        if (got < 0)  { perror("glproxy-srv: recvmsg hdr"); break; }
        if (got != (ssize_t)sizeof(h)) {
            fprintf(stderr, "glproxy-srv: short hdr: %zd\n", got); break;
        }
        if (h.len > SERVE_BUF_SZ) {
            fprintf(stderr, "glproxy-srv: payload too big: %u\n", h.len); break;
        }
        if (h.len && read_all(fd, buf, h.len) <= 0) {
            perror("glproxy-srv: recv payload"); break;
        }
        if (getenv("GLP_TRACE"))
            fprintf(stderr, "glproxy-srv: op=0x%x len=%u flags=0x%x fd=%d\n",
                    h.opcode, h.len, h.flags, fd_in);


        if (h.opcode == OP_glReadPixels) {
            if (activity_since_present > 0) {
                idle_streak = 0;
            } else {
                if (idle_streak < g_idle_after) idle_streak++;
            }
            int idle = idle_streak >= g_idle_after;

            int target_fps = idle ? g_idle_fps : g_active_fps;
            if (target_fps > 0 && last_readback_ns) {
                uint64_t period_ns = 1000000000ull / (uint64_t)target_fps;
                sleep_until_ns(last_readback_ns + period_ns);
            }
            last_readback_ns = now_ns();
            activity_since_present = 0;
        } else if (!is_bookkeeping_op(h.opcode)) {
            activity_since_present++;
        }

        uint32_t reply_len = 0;
        glp_dispatch(h.opcode, buf, h.len, fd_in,
                     reply_buf, SERVE_BUF_SZ, &reply_len);
        if (h.flags & GLP_FLAG_EXPECTS_REPLY) {
            struct glp_reply_hdr rh = { 0, reply_len };
            send_all(fd, &rh, sizeof(rh));
            if (reply_len) send_all(fd, reply_buf, reply_len);
        }
    }
    free(buf);
    free(reply_buf);
}

void glp_log_unimpl(const char *name)
{
    fprintf(stderr, "glproxy-srv: unimpl %s\n", name);
}


static void *worker(void *arg)
{
    int fd = (int)(intptr_t)arg;
    if (glp_egl_make_thread_current() != 0) {
        fprintf(stderr, "glproxy-srv: worker: failed to bind ctx, closing fd=%d\n", fd);
        close(fd);
        return NULL;
    }
    fprintf(stderr, "glproxy-srv: client connected fd=%d\n", fd);
    serve(fd);
    close(fd);


    return NULL;
}

int main(void)
{
    if (glp_egl_init() < 0) {
        fprintf(stderr, "glproxy-srv: EGL init failed, aborting\n");
        return 1;
    }
    const char *path = getenv("GLPROXY_SOCKET");
    if (!path) path = "/tmp/halium-virgl.sock";
    unlink(path);
    int s = socket(AF_UNIX, SOCK_STREAM, 0);
    if (s < 0) { perror("socket"); return 1; }
    struct sockaddr_un sa = { .sun_family = AF_UNIX };
    strncpy(sa.sun_path, path, sizeof(sa.sun_path) - 1);
    if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) < 0) { perror("bind"); return 1; }
    if (listen(s, 16) < 0) { perror("listen"); return 1; }
    fprintf(stderr, "glproxy-srv: listening on %s\n", path);
    for (;;) {
        int c = accept(s, NULL, NULL);
        if (c < 0) { perror("accept"); continue; }
        pthread_t tid;
        if (pthread_create(&tid, NULL, worker, (void *)(intptr_t)c) != 0) {
            perror("glproxy-srv: pthread_create");
            close(c);
            continue;
        }
        pthread_detach(tid);
    }
}
