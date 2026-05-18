

#define _GNU_SOURCE
#include <wayland-client.h>
#include <wayland-egl.h>
#include "linux-dmabuf-unstable-v1-client-protocol.h"
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/dma-heap.h>
#include "glp_ext.h"

#define DRM_FORMAT_XRGB8888 0x34325258
#define DRM_FORMAT_ARGB8888 0x34325241
#define DRM_FORMAT_ABGR8888 0x34324241


struct wl_pool_buf {
    int fd;
    uint32_t w, h, stride;
    struct wl_buffer *buf;
    int busy;
};

static struct {
    struct wl_display  *dpy;
    struct wl_surface  *surf;
    struct wl_egl_window *win;
    struct zwp_linux_dmabuf_v1 *dmabuf;
    uint32_t fmt;
    uint32_t w, h;
    struct wl_pool_buf bo[2];
    int back;
    int initialized;
    int connected_callbacks;
    struct wl_callback *frame_cb;
    int frame_pending;
} g;


static struct wl_egl_window *(*real_wl_egl_window_create)(struct wl_surface *,
        int width, int height);
static void (*real_wl_egl_window_destroy)(struct wl_egl_window *);
static void (*real_wl_egl_window_resize)(struct wl_egl_window *,
        int width, int height, int dx, int dy);
static void (*real_wl_egl_window_get_attached_size)(struct wl_egl_window *,
        int *w, int *h);


static void *real_wlegl_handle(void) {
    static void *h = NULL;
    if (!h) {
        h = dlopen("libwayland-egl.so.1", RTLD_NOW | RTLD_GLOBAL);
    }
    return h;
}
#define LOAD(fn) do { \
    if (!real_##fn) { \
        real_##fn = dlsym(RTLD_NEXT, #fn); \
        if (!real_##fn) { \
            void *h = real_wlegl_handle(); \
            if (h) real_##fn = dlsym(h, #fn); \
        } \
        if (!real_##fn) { \
            fprintf(stderr, "glproxy/wl: failed to resolve %s: %s\n", \
                    #fn, dlerror()); \
        } \
    } \
} while (0)


static void dmabuf_format(void *data, struct zwp_linux_dmabuf_v1 *dmabuf,
                          uint32_t format) { (void)data; (void)dmabuf; (void)format; }
static void dmabuf_modifier(void *data, struct zwp_linux_dmabuf_v1 *dmabuf,
                            uint32_t format, uint32_t mod_hi, uint32_t mod_lo)
{ (void)data; (void)dmabuf; (void)format; (void)mod_hi; (void)mod_lo; }
static const struct zwp_linux_dmabuf_v1_listener dmabuf_listener = {
    dmabuf_format, dmabuf_modifier,
};

static void registry_global(void *data, struct wl_registry *r, uint32_t name,
                            const char *iface, uint32_t version)
{
    (void)data;
    if (!strcmp(iface, "zwp_linux_dmabuf_v1")) {
        uint32_t v = version < 3 ? version : 3;
        g.dmabuf = wl_registry_bind(r, name, &zwp_linux_dmabuf_v1_interface, v);
        zwp_linux_dmabuf_v1_add_listener(g.dmabuf, &dmabuf_listener, NULL);
    }
}
static void registry_remove(void *data, struct wl_registry *r, uint32_t name)
{ (void)data; (void)r; (void)name; }
static const struct wl_registry_listener reg_listener = {
    registry_global, registry_remove,
};


static int ensure_dmabuf_bound(struct wl_display *dpy)
{
    if (g.dmabuf) return 0;
    g.dpy = dpy;
    struct wl_registry *r = wl_display_get_registry(dpy);
    wl_registry_add_listener(r, &reg_listener, NULL);
    wl_display_roundtrip(dpy);
    if (!g.dmabuf) {
        fprintf(stderr, "glproxy/wl: zwp_linux_dmabuf_v1 not advertised "
                "by compositor\n");
        return -1;
    }
    return 0;
}


static inline uint32_t align_up_64(uint32_t v) { return (v + 63u) & ~63u; }


static int alloc_dmabuf(uint32_t w, uint32_t h, uint32_t *out_stride,
                        uint64_t *out_size)
{
    uint32_t aligned_w = align_up_64(w);
    uint32_t stride = aligned_w * 4;
    uint64_t size = (uint64_t)stride * h;
    int hp = open("/dev/dma_heap/system", O_RDWR);
    if (hp < 0) { perror("glproxy/wl: open dma_heap"); return -1; }
    struct dma_heap_allocation_data ad = { .len = size, .fd_flags = O_RDWR | O_CLOEXEC };
    if (ioctl(hp, DMA_HEAP_IOCTL_ALLOC, &ad) < 0) {
        perror("glproxy/wl: DMA_HEAP_ALLOC"); close(hp); return -1;
    }
    close(hp);
    *out_stride = stride;
    *out_size = size;
    return ad.fd;
}


static struct wl_buffer *make_wl_buffer(struct wl_pool_buf *b)
{
    struct zwp_linux_buffer_params_v1 *params =
        zwp_linux_dmabuf_v1_create_params(g.dmabuf);
    zwp_linux_buffer_params_v1_add(params, b->fd, 0, 0, b->stride, 0, 0);
    struct wl_buffer *buf = zwp_linux_buffer_params_v1_create_immed(
            params, (int)b->w, (int)b->h, g.fmt, 0);
    zwp_linux_buffer_params_v1_destroy(params);
    return buf;
}


static void frame_done(void *data, struct wl_callback *cb, uint32_t cb_data)
{
    (void)data; (void)cb_data;
    if (cb) wl_callback_destroy(cb);
    g.frame_cb = NULL;
    g.frame_pending = 0;
}
static const struct wl_callback_listener frame_listener = { frame_done };


static void buffer_release(void *data, struct wl_buffer *buf)
{
    (void)buf;
    struct wl_pool_buf *b = data;
    b->busy = 0;
}
static const struct wl_buffer_listener buf_listener = { buffer_release };


void glp_wl_record_egl_window(struct wl_egl_window *win, struct wl_surface *s,
                              int w, int h)
{
    g.win = win;
    g.surf = s;
    g.w = (uint32_t)w;
    g.h = (uint32_t)h;
}


int glp_wl_attach(void *native_window, struct wl_display *dpy)
{
    if (!g.win || g.win != native_window) return 0;
    if (g.initialized) return 1;
    if (ensure_dmabuf_bound(dpy)) return 0;


    g.w = align_up_64(g.w);


    g.fmt = DRM_FORMAT_XRGB8888;
    {
        const char *ov = getenv("GLP_WL_FOURCC");
        if (ov && *ov) {
            uint32_t v = (uint32_t)strtoul(ov, NULL, 0);
            if (v) {
                fprintf(stderr,
                        "glproxy/wl: GLP_WL_FOURCC override 0x%x -> 0x%x\n",
                        g.fmt, v);
                g.fmt = v;
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        struct wl_pool_buf *b = &g.bo[i];
        uint64_t size;
        b->fd = alloc_dmabuf(g.w, g.h, &b->stride, &size);
        if (b->fd < 0) return 0;
        b->w = g.w; b->h = g.h; b->buf = NULL; b->busy = 0;
    }

    glp_set_output_dmabuf(g.bo[0].fd, g.w, g.h, g.bo[0].stride, g.fmt);
    g.back = 0;
    g.initialized = 1;
    fprintf(stderr, "glproxy/wl: attached %ux%u, dmabuf-v1 bound\n", g.w, g.h);
    return 1;
}


void glp_wl_swap(void)
{
    if (!g.initialized) return;

    struct wl_pool_buf *b = &g.bo[g.back];
    if (!b->buf) {
        b->buf = make_wl_buffer(b);
        wl_buffer_add_listener(b->buf, &buf_listener, b);
    }
    b->busy = 1;


    if (getenv("GLP_WL_DEBUG")) {
        static int n = 0;
        if (n < 8) {
            n++;
            size_t map_sz = (size_t)b->stride * g.h;
            void *p = mmap(NULL, map_sz, PROT_READ, MAP_SHARED, b->fd, 0);
            if (p != MAP_FAILED) {
                uint32_t *row_top = (uint32_t *)p;
                uint32_t *row_mid = (uint32_t *)((uint8_t *)p + (g.h / 2) * b->stride);
                uint32_t *row_bot = (uint32_t *)((uint8_t *)p + (g.h - 1) * b->stride);
                size_t nz = 0;
                size_t total = (size_t)g.w * g.h;

                for (uint32_t y = 0; y < g.h; y += 8) {
                    uint32_t *r = (uint32_t *)((uint8_t *)p + y * b->stride);
                    for (uint32_t x = 0; x < g.w; x += 64) {
                        if (r[x] & 0x00ffffff) nz++;
                    }
                }
                fprintf(stderr,
                    "glproxy/wl: swap #%d size=%ux%u stride=%u back=%d "
                    "tl=%08x mid=%08x br=%08x nonzero_samples=%zu/%zu\n",
                    n, g.w, g.h, b->stride, g.back,
                    row_top[g.w / 2], row_mid[g.w / 2], row_bot[g.w / 2],
                    nz, total / (8 * 64));
                munmap(p, map_sz);
            } else {
                fprintf(stderr, "glproxy/wl: swap #%d mmap failed: %s\n",
                        n, strerror(errno));
            }
        }
    }

    wl_surface_attach(g.surf, b->buf, 0, 0);
    wl_surface_damage_buffer(g.surf, 0, 0, (int)g.w, (int)g.h);

    if (!g.frame_cb) {
        g.frame_cb = wl_surface_frame(g.surf);
        wl_callback_add_listener(g.frame_cb, &frame_listener, NULL);
        g.frame_pending = 1;
    }
    wl_surface_commit(g.surf);
    wl_display_flush(g.dpy);


    while (wl_display_prepare_read(g.dpy) < 0) wl_display_dispatch_pending(g.dpy);
    wl_display_flush(g.dpy);
    wl_display_read_events(g.dpy);
    wl_display_dispatch_pending(g.dpy);


    int next = 1 - g.back;
    if (g.bo[next].busy) {

        while (g.bo[next].busy) {
            wl_display_dispatch(g.dpy);
        }
    }
    g.back = next;
    glp_set_output_dmabuf(g.bo[g.back].fd, g.w, g.h,
                          g.bo[g.back].stride, g.fmt);
}


struct wl_egl_window *wl_egl_window_create(struct wl_surface *surface,
                                           int width, int height)
{
    LOAD(wl_egl_window_create);
    struct wl_egl_window *win = real_wl_egl_window_create(surface, width, height);
    if (win) glp_wl_record_egl_window(win, surface, width, height);
    return win;
}

void wl_egl_window_destroy(struct wl_egl_window *win)
{
    LOAD(wl_egl_window_destroy);
    if (g.win == win) {
        for (int i = 0; i < 2; i++) {
            if (g.bo[i].buf) wl_buffer_destroy(g.bo[i].buf);
            if (g.bo[i].fd >= 0) close(g.bo[i].fd);
        }
        memset(&g, 0, sizeof(g));
    }
    real_wl_egl_window_destroy(win);
}

void wl_egl_window_resize(struct wl_egl_window *win, int width, int height,
                          int dx, int dy)
{
    LOAD(wl_egl_window_resize);
    real_wl_egl_window_resize(win, width, height, dx, dy);

    if (g.win != win) return;
    if ((uint32_t)width == g.w && (uint32_t)height == g.h) return;
    if (width <= 0 || height <= 0) return;

    if (!g.initialized) {


        g.w = (uint32_t)width;
        g.h = (uint32_t)height;
        return;
    }


    for (int i = 0; i < 2; i++) {
        if (g.bo[i].buf) { wl_buffer_destroy(g.bo[i].buf); g.bo[i].buf = NULL; }
        if (g.bo[i].fd >= 0) { close(g.bo[i].fd); g.bo[i].fd = -1; }
        g.bo[i].busy = 0;
    }

    g.w = align_up_64((uint32_t)width);
    g.h = (uint32_t)height;
    for (int i = 0; i < 2; i++) {
        struct wl_pool_buf *b = &g.bo[i];
        uint64_t size;
        b->fd = alloc_dmabuf(g.w, g.h, &b->stride, &size);
        if (b->fd < 0) {
            fprintf(stderr, "glproxy/wl: resize alloc_dmabuf failed\n");
            return;
        }
        b->w = g.w; b->h = g.h; b->buf = NULL; b->busy = 0;
    }
    g.back = 0;
    glp_set_output_dmabuf(g.bo[0].fd, g.w, g.h, g.bo[0].stride, g.fmt);
    fprintf(stderr, "glproxy/wl: resized to %ux%u\n", g.w, g.h);
}
