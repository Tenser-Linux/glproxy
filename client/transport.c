#include "transport.h"
#include "glproxy_proto.h"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

static int g_sock = -1;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

static void connect_once(void)
{
    if (g_sock >= 0) return;
    const char *path = getenv("GLPROXY_SOCKET");
    if (!path) path = "/tmp/halium-virgl.sock";
    int s = socket(AF_UNIX, SOCK_STREAM, 0);
    if (s < 0) { perror("glproxy: socket"); abort(); }
    struct sockaddr_un sa = { .sun_family = AF_UNIX };
    strncpy(sa.sun_path, path, sizeof(sa.sun_path) - 1);
    if (connect(s, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        fprintf(stderr, "glproxy: connect %s: ", path);
        perror("");
        abort();
    }
    g_sock = s;
}

static void send_all(const void *buf, size_t n)
{
    const char *p = buf;
    while (n) {
        ssize_t r = send(g_sock, p, n, MSG_NOSIGNAL);
        if (r <= 0) { perror("glproxy: send"); abort(); }
        p += r; n -= r;
    }
}

void glp_send_cmd(uint16_t opcode, uint16_t flags,
                  const void *payload, uint32_t len)
{
    pthread_mutex_lock(&g_lock);
    connect_once();
    struct glp_cmd_hdr h = { opcode, flags, len };
    send_all(&h, sizeof(h));
    if (len) send_all(payload, len);
    pthread_mutex_unlock(&g_lock);
}

static void recv_all(void *buf, size_t n)
{
    char *p = buf;
    while (n) {
        ssize_t r = recv(g_sock, p, n, 0);
        if (r <= 0) { perror("glproxy: recv"); abort(); }
        p += r; n -= r;
    }
}

uint32_t glp_call(uint16_t opcode, const void *payload, uint32_t len,
                  void *reply_buf, uint32_t reply_cap)
{
    pthread_mutex_lock(&g_lock);
    connect_once();
    struct glp_cmd_hdr h = { opcode, GLP_FLAG_EXPECTS_REPLY, len };
    send_all(&h, sizeof(h));
    if (len) send_all(payload, len);
    struct glp_reply_hdr r;
    recv_all(&r, sizeof(r));
    if (r.len > reply_cap) {
        fprintf(stderr, "glproxy: reply too big: %u > %u\n", r.len, reply_cap);
        abort();
    }
    if (r.len) recv_all(reply_buf, r.len);
    pthread_mutex_unlock(&g_lock);
    return r.len;
}

uint32_t glp_call_fd(uint16_t opcode, int fd,
                     const void *payload, uint32_t len,
                     void *reply_buf, uint32_t reply_cap)
{
    pthread_mutex_lock(&g_lock);
    connect_once();
    struct glp_cmd_hdr h = { opcode,
        GLP_FLAG_EXPECTS_REPLY | GLP_FLAG_HAS_FD, len };


    struct iovec iov[2] = {
        { .iov_base = &h, .iov_len = sizeof(h) },
        { .iov_base = (void *)payload, .iov_len = len },
    };
    char cbuf[CMSG_SPACE(sizeof(int))];
    struct msghdr m = {
        .msg_iov = iov, .msg_iovlen = len ? 2 : 1,
        .msg_control = cbuf, .msg_controllen = sizeof(cbuf),
    };
    struct cmsghdr *c = CMSG_FIRSTHDR(&m);
    c->cmsg_level = SOL_SOCKET;
    c->cmsg_type  = SCM_RIGHTS;
    c->cmsg_len   = CMSG_LEN(sizeof(int));
    *(int *)CMSG_DATA(c) = fd;
    if (sendmsg(g_sock, &m, MSG_NOSIGNAL) < 0) {
        perror("glproxy: sendmsg"); abort();
    }
    struct glp_reply_hdr r;
    recv_all(&r, sizeof(r));
    if (r.len > reply_cap) {
        fprintf(stderr, "glproxy: reply too big: %u > %u\n", r.len, reply_cap);
        abort();
    }
    if (r.len) recv_all(reply_buf, r.len);
    pthread_mutex_unlock(&g_lock);
    return r.len;
}

void glp_not_implemented(const char *name)
{
    fprintf(stderr, "glproxy: not implemented yet: %s\n", name);
}
