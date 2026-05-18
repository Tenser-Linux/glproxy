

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
#include <stdint.h>
#include <linux/dma-heap.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm/drm_fourcc.h>

#define SOCK "/tmp/halium-virgl.sock"


#define OP_glAttachShader            1
#define OP_glBindBuffer              3
#define OP_glBufferData             12
#define OP_glClear                  15
#define OP_glClearColor             16
#define OP_glCompileShader          20
#define OP_glCreateProgram          25
#define OP_glCreateShader           26
#define OP_glDeleteShader           32
#define OP_glDrawArrays             40
#define OP_glEnableVertexAttribArray 43
#define OP_glGenBuffers             49
#define OP_glGetAttribLocation      57
#define OP_glGetProgramiv           64
#define OP_glGetProgramInfoLog      65
#define OP_glGetShaderiv            67
#define OP_glGetShaderInfoLog       68
#define OP_glLinkProgram            89
#define OP_glShaderSource           98
#define OP_glUseProgram            130
#define OP_glVertexAttribPointer   140
#define OP_glViewport              141
#define OP_glp_set_output_dmabuf 0x8000
#define OP_glp_present           0x8001

#define EXPECTS_REPLY 0x1
#define HAS_FD        0x2

#define GL_FRAGMENT_SHADER 0x8B30
#define GL_VERTEX_SHADER   0x8B31
#define GL_COMPILE_STATUS  0x8B81
#define GL_LINK_STATUS     0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84
#define GL_ARRAY_BUFFER    0x8892
#define GL_STATIC_DRAW     0x88E4
#define GL_FLOAT           0x1406
#define GL_FALSE           0
#define GL_TRIANGLES       0x0004
#define GL_COLOR_BUFFER_BIT 0x4000

struct __attribute__((packed)) cmd_hdr  { uint16_t op, flags; uint32_t len; };
struct __attribute__((packed)) reply_hdr{ uint32_t status, len; };

static int g_sock;

static void sock_send_all(const void *b, size_t n) {
    const char *p = b;
    while (n) { ssize_t r = send(g_sock, p, n, MSG_NOSIGNAL);
        if (r <= 0) { perror("send"); exit(1); } p += r; n -= r; }
}
static void sock_recv_all(void *b, size_t n) {
    char *p = b;
    while (n) { ssize_t r = recv(g_sock, p, n, MSG_WAITALL);
        if (r <= 0) { perror("recv"); exit(1); } p += r; n -= r; }
}

static void send_cmd(uint16_t op, const void *payload, uint32_t len) {
    struct cmd_hdr h = { op, 0, len };
    sock_send_all(&h, sizeof(h));
    if (len) sock_send_all(payload, len);
}
static uint32_t call_cmd(uint16_t op, const void *payload, uint32_t len,
                         void *reply, uint32_t cap) {
    struct cmd_hdr h = { op, EXPECTS_REPLY, len };
    sock_send_all(&h, sizeof(h));
    if (len) sock_send_all(payload, len);
    struct reply_hdr r;
    sock_recv_all(&r, sizeof(r));
    if (r.len > cap) { fprintf(stderr, "reply too big\n"); exit(1); }
    if (r.len) sock_recv_all(reply, r.len);
    return r.len;
}
static void send_with_fd(uint16_t op, int fd, const void *payload, uint32_t len) {
    struct cmd_hdr h = { op, EXPECTS_REPLY | HAS_FD, len };
    struct iovec iov[2] = { { &h, sizeof(h) }, { (void *)payload, len } };
    char cbuf[CMSG_SPACE(sizeof(int))];
    struct msghdr m = { .msg_iov = iov, .msg_iovlen = len ? 2 : 1,
        .msg_control = cbuf, .msg_controllen = sizeof(cbuf) };
    struct cmsghdr *c = CMSG_FIRSTHDR(&m);
    c->cmsg_level = SOL_SOCKET; c->cmsg_type = SCM_RIGHTS;
    c->cmsg_len = CMSG_LEN(sizeof(int));
    memcpy(CMSG_DATA(c), &fd, sizeof(int));
    if (sendmsg(g_sock, &m, MSG_NOSIGNAL) < 0) { perror("sendmsg"); exit(1); }
    struct reply_hdr r; sock_recv_all(&r, sizeof(r));
    int32_t rc = -1; if (r.len) sock_recv_all(&rc, r.len);
    if (rc != 0) fprintf(stderr, "set_output rc=%d\n", rc);
}


static uint32_t gl_create_shader(uint32_t type) {
    uint32_t out = 0;
    call_cmd(OP_glCreateShader, &type, 4, &out, 4);
    return out;
}
static void gl_shader_source(uint32_t shader, const char *src) {
    uint32_t slen = (uint32_t)strlen(src);
    uint32_t total = 8 + 4 + slen;
    char *buf = malloc(total);
    memcpy(buf,   &shader, 4);
    uint32_t one = 1;
    memcpy(buf+4, &one,    4);
    memcpy(buf+8, &slen,   4);
    memcpy(buf+12, src, slen);
    send_cmd(OP_glShaderSource, buf, total);
    free(buf);
}
static void gl_compile_shader(uint32_t shader) {
    send_cmd(OP_glCompileShader, &shader, 4);
}
static int32_t gl_get_shader_iv(uint32_t shader, uint32_t pname) {
    uint32_t args[2] = { shader, pname };
    int32_t v = 0;
    call_cmd(OP_glGetShaderiv, args, sizeof(args), &v, sizeof(v));
    return v;
}
static int32_t gl_get_program_iv(uint32_t prog, uint32_t pname) {
    uint32_t args[2] = { prog, pname };
    int32_t v = 0;
    call_cmd(OP_glGetProgramiv, args, sizeof(args), &v, sizeof(v));
    return v;
}
static void gl_get_shader_info_log(uint32_t shader, int32_t bufSize,
                                   char *out_log) {
    uint32_t args[2] = { shader, (uint32_t)bufSize };
    char *reply = malloc(4 + bufSize);
    call_cmd(OP_glGetShaderInfoLog, args, sizeof(args), reply, 4 + bufSize);
    int32_t n; memcpy(&n, reply, 4);
    if (n > 0) memcpy(out_log, reply + 4, n);
    out_log[(n > 0 && n < bufSize) ? n : 0] = 0;
    free(reply);
}
static void gl_get_program_info_log(uint32_t prog, int32_t bufSize,
                                    char *out_log) {
    uint32_t args[2] = { prog, (uint32_t)bufSize };
    char *reply = malloc(4 + bufSize);
    call_cmd(OP_glGetProgramInfoLog, args, sizeof(args), reply, 4 + bufSize);
    int32_t n; memcpy(&n, reply, 4);
    if (n > 0) memcpy(out_log, reply + 4, n);
    out_log[(n > 0 && n < bufSize) ? n : 0] = 0;
    free(reply);
}
static uint32_t gl_create_program(void) {
    uint32_t out = 0;
    call_cmd(OP_glCreateProgram, NULL, 0, &out, 4);
    return out;
}
static void gl_attach_shader(uint32_t prog, uint32_t shader) {
    uint32_t a[2] = { prog, shader };
    send_cmd(OP_glAttachShader, a, 8);
}
static void gl_link_program(uint32_t prog) {
    send_cmd(OP_glLinkProgram, &prog, 4);
}
static void gl_use_program(uint32_t prog) {
    send_cmd(OP_glUseProgram, &prog, 4);
}
static int32_t gl_get_attrib_location(uint32_t prog, const char *name) {
    uint32_t nlen = strlen(name) + 1;
    uint32_t total = 4 + nlen;
    char *buf = malloc(total);
    memcpy(buf, &prog, 4);
    memcpy(buf + 4, name, nlen);
    int32_t loc = -1;
    call_cmd(OP_glGetAttribLocation, buf, total, &loc, 4);
    free(buf);
    return loc;
}
static uint32_t gl_gen_buffer(void) {
    uint32_t n = 1, id = 0;
    call_cmd(OP_glGenBuffers, &n, 4, &id, 4);
    return id;
}
static void gl_bind_buffer(uint32_t target, uint32_t buf) {
    uint32_t a[2] = { target, buf };
    send_cmd(OP_glBindBuffer, a, 8);
}
static void gl_buffer_data(uint32_t target, int64_t size, const void *data, uint32_t usage) {
    uint32_t hsz = 16;
    uint32_t total = hsz + (data ? (uint32_t)size : 0);
    char *buf = malloc(total);
    memcpy(buf,    &target, 4);
    memcpy(buf+4,  &size,   8);
    memcpy(buf+12, &usage,  4);
    if (data) memcpy(buf + hsz, data, (size_t)size);
    send_cmd(OP_glBufferData, buf, total);
    free(buf);
}
static void gl_vertex_attrib_pointer(uint32_t index, int32_t size, uint32_t type,
                                     uint8_t normalized, int32_t stride, uint64_t ptr) {
    struct __attribute__((packed)) {
        uint32_t index; int32_t size; uint32_t type;
        uint8_t normalized; int32_t stride; uint64_t ptr;
    } a = { index, size, type, normalized, stride, ptr };
    send_cmd(OP_glVertexAttribPointer, &a, sizeof(a));
}
static void gl_enable_vertex_attrib_array(uint32_t index) {
    send_cmd(OP_glEnableVertexAttribArray, &index, 4);
}
static void gl_clear_color(float r, float g, float b, float a) {
    float c[4] = { r, g, b, a };
    send_cmd(OP_glClearColor, c, sizeof(c));
}
static void gl_clear(uint32_t mask) { send_cmd(OP_glClear, &mask, 4); }
static void gl_viewport(int32_t x, int32_t y, int32_t w, int32_t h) {
    int32_t a[4] = { x, y, w, h };
    send_cmd(OP_glViewport, a, 16);
}
static void gl_draw_arrays(uint32_t mode, int32_t first, int32_t count) {
    int32_t a[3] = { (int32_t)mode, first, count };
    send_cmd(OP_glDrawArrays, a, 12);
}
static void glp_present(void) {
    int32_t rc = -1;
    call_cmd(OP_glp_present, NULL, 0, &rc, 4);
}


static const char *VS =
    "#version 300 es\n"
    "in vec2 pos;\n"
    "void main() { gl_Position = vec4(pos, 0.0, 1.0); }\n";


static const char *FS =
    "#version 300 es\n"
    "precision mediump float;\n"
    "out vec4 frag;\n"
    "void main() {\n"
    "  vec4 c = vec4(1.0, 0.4, 0.0, 1.0); /* desired orange */\n"
    "  frag = vec4(c.a, c.b, c.g, c.r);   /* reversed for this panel */\n"
    "}\n";

static uint32_t compile_shader(uint32_t type, const char *src, const char *label) {
    uint32_t s = gl_create_shader(type);
    gl_shader_source(s, src);
    gl_compile_shader(s);
    int32_t status = gl_get_shader_iv(s, GL_COMPILE_STATUS);
    if (!status) {
        int32_t lln = gl_get_shader_iv(s, GL_INFO_LOG_LENGTH);
        char *log = calloc(1, lln + 1);
        gl_get_shader_info_log(s, lln, log);
        fprintf(stderr, "%s compile failed: %s\n", label, log);
        free(log);
        exit(1);
    }
    fprintf(stderr, "%s compiled (id=%u)\n", label, s);
    return s;
}

int main(void) {

    int drm = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    if (drm < 0) { perror("open card0"); return 1; }
    if (drmSetMaster(drm) < 0) { perror("drmSetMaster"); return 1; }
    drmModeRes *res = drmModeGetResources(drm);
    drmModeConnector *conn = NULL;
    for (int i = 0; i < res->count_connectors; i++) {
        drmModeConnector *c = drmModeGetConnector(drm, res->connectors[i]);
        if (c && c->connection == DRM_MODE_CONNECTED && c->count_modes > 0) {
            conn = c; break;
        }
        if (c) drmModeFreeConnector(c);
    }
    drmModeModeInfo mode = conn->modes[0];
    drmModeEncoder *enc = drmModeGetEncoder(drm, conn->encoder_id);
    uint32_t crtc_id = enc ? enc->crtc_id : res->crtcs[0];
    uint32_t W = mode.hdisplay, H = mode.vdisplay;
    uint32_t stride = W * 4;
    uint64_t size = (uint64_t)stride * H;
    fprintf(stderr, "panel %ux%u@%u crtc=%u\n", W, H, mode.vrefresh, crtc_id);


    int hp = open("/dev/dma_heap/system", O_RDWR);
    struct dma_heap_allocation_data ad = {
        .len = size, .fd_flags = O_RDWR | O_CLOEXEC };
    if (ioctl(hp, DMA_HEAP_IOCTL_ALLOC, &ad) < 0) { perror("DMA_ALLOC"); return 1; }
    int dmafd = ad.fd; close(hp);


    g_sock = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un sa = { .sun_family = AF_UNIX };
    strncpy(sa.sun_path, SOCK, sizeof(sa.sun_path) - 1);
    if (connect(g_sock, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        perror("connect glproxy"); return 1;
    }


    struct __attribute__((packed)) {
        uint32_t width, height, stride, fourcc;
    } so = { W, H, stride, DRM_FORMAT_ABGR8888 };
    send_with_fd(OP_glp_set_output_dmabuf, dmafd, &so, sizeof(so));
    fprintf(stderr, "output bound\n");


    uint32_t vs = compile_shader(GL_VERTEX_SHADER,   VS, "VS");
    uint32_t fs = compile_shader(GL_FRAGMENT_SHADER, FS, "FS");
    uint32_t prog = gl_create_program();
    gl_attach_shader(prog, vs);
    gl_attach_shader(prog, fs);
    gl_link_program(prog);
    int32_t link_ok = gl_get_program_iv(prog, GL_LINK_STATUS);
    if (!link_ok) {
        char log[1024]; gl_get_program_info_log(prog, sizeof(log), log);
        fprintf(stderr, "link failed: %s\n", log); return 1;
    }
    fprintf(stderr, "program linked (id=%u)\n", prog);
    int32_t pos_loc = gl_get_attrib_location(prog, "pos");
    fprintf(stderr, "attrib 'pos' loc=%d\n", pos_loc);


    float verts[] = {  0.0f,  0.6f,
                      -0.6f, -0.6f,
                       0.6f, -0.6f };
    uint32_t vbo = gl_gen_buffer();
    gl_bind_buffer(GL_ARRAY_BUFFER, vbo);
    gl_buffer_data(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    gl_vertex_attrib_pointer(pos_loc, 2, GL_FLOAT, GL_FALSE, 0, 0);
    gl_enable_vertex_attrib_array(pos_loc);


    gl_viewport(0, 0, W, H);


    gl_clear_color(0.05f, 0.0f, 0.0f, 0.0f);
    gl_clear(GL_COLOR_BUFFER_BIT);
    gl_use_program(prog);
    gl_draw_arrays(GL_TRIANGLES, 0, 3);
    glp_present();
    fprintf(stderr, "drew triangle\n");


    uint32_t handle = 0;
    if (drmPrimeFDToHandle(drm, dmafd, &handle) < 0) { perror("PrimeFDToHandle"); return 1; }
    uint32_t hs[4] = { handle }, ps[4] = { stride }, of[4] = { 0 };
    uint32_t fb = 0;
    if (drmModeAddFB2(drm, W, H, DRM_FORMAT_ABGR8888, hs, ps, of, &fb, 0) < 0) {
        perror("AddFB2"); return 1;
    }
    if (drmModeSetCrtc(drm, crtc_id, fb, 0, 0, &conn->connector_id, 1, &mode) < 0) {
        perror("SetCrtc"); return 1;
    }
    fprintf(stderr, "scanned out — orange triangle on dark background. 8s.\n");
    sleep(8);

    drmModeRmFB(drm, fb);
    drmDropMaster(drm);
    return 0;
}
