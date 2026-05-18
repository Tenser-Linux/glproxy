

#define _GNU_SOURCE
#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "glp_ext.h"


struct gbm_device;
struct gbm_surface;
struct gbm_bo;


static struct gbm_surface *(*real_gbm_surface_create)(struct gbm_device *,
        uint32_t w, uint32_t h, uint32_t format, uint32_t flags);
static void (*real_gbm_surface_destroy)(struct gbm_surface *);
static struct gbm_bo *(*real_gbm_bo_create)(struct gbm_device *,
        uint32_t w, uint32_t h, uint32_t format, uint32_t flags);
static void (*real_gbm_bo_destroy)(struct gbm_bo *);
static int      (*real_gbm_bo_get_fd)(struct gbm_bo *);
static uint32_t (*real_gbm_bo_get_stride)(struct gbm_bo *);
static uint32_t (*real_gbm_bo_get_width)(struct gbm_bo *);
static uint32_t (*real_gbm_bo_get_height)(struct gbm_bo *);
static uint32_t (*real_gbm_bo_get_format)(struct gbm_bo *);

#define LOAD_NEXT(name) \
    if (!real_##name) real_##name = dlsym(RTLD_NEXT, #name)

static void load_real(void)
{
    LOAD_NEXT(gbm_surface_create);
    LOAD_NEXT(gbm_surface_destroy);
    LOAD_NEXT(gbm_bo_create);
    LOAD_NEXT(gbm_bo_destroy);
    LOAD_NEXT(gbm_bo_get_fd);
    LOAD_NEXT(gbm_bo_get_stride);
    LOAD_NEXT(gbm_bo_get_width);
    LOAD_NEXT(gbm_bo_get_height);
    LOAD_NEXT(gbm_bo_get_format);
}


static struct {
    struct gbm_surface *surf;
    struct gbm_device  *dev;
    uint32_t w, h, format, flags;
    struct gbm_bo *bo[2];
    int back;
    int front;
    int initialized;
} g;


void glp_gbm_attach(void *native_window)
{
    if (!g.surf || g.surf != native_window) return;
    if (g.initialized) return;
    load_real();

    fprintf(stderr, "glproxy: gbm_attach surf=%p dev=%p %ux%u fmt=0x%x flags=0x%x\n",
            (void*)g.surf, (void*)g.dev, g.w, g.h, g.format, g.flags);
    fprintf(stderr, "glproxy: real_gbm_bo_create=%p real_gbm_bo_get_fd=%p\n",
            (void*)real_gbm_bo_create, (void*)real_gbm_bo_get_fd);
    for (int i = 0; i < 2; i++) {
        g.bo[i] = real_gbm_bo_create(g.dev, g.w, g.h, g.format, g.flags);
        fprintf(stderr, "glproxy: bo[%d] = %p\n", i, (void*)g.bo[i]);
        if (!g.bo[i]) {
            fprintf(stderr, "glproxy: gbm_bo_create failed\n");
            return;
        }
    }
    g.back = 0;
    g.front = -1;
    g.initialized = 1;


    int fd = real_gbm_bo_get_fd(g.bo[0]);
    uint32_t stride = real_gbm_bo_get_stride(g.bo[0]);
    glp_set_output_dmabuf(fd, g.w, g.h, stride, g.format);
    close(fd);
}


void glp_gbm_swap(void)
{
    if (!g.initialized) return;
    g.front = g.back;
    g.back = 1 - g.back;
    int fd = real_gbm_bo_get_fd(g.bo[g.back]);
    uint32_t stride = real_gbm_bo_get_stride(g.bo[g.back]);
    glp_set_output_dmabuf(fd, g.w, g.h, stride, g.format);
    close(fd);
}


struct gbm_surface *gbm_surface_create(struct gbm_device *dev,
        uint32_t w, uint32_t h, uint32_t format, uint32_t flags)
{
    load_real();
    struct gbm_surface *s = real_gbm_surface_create(dev, w, h, format, flags);
    if (s && !g.initialized) {
        g.surf = s; g.dev = dev;
        g.w = w; g.h = h; g.format = format; g.flags = flags;
    }
    fprintf(stderr, "glproxy: gbm_surface_create %ux%u fmt=0x%x flags=0x%x -> %p\n",
            w, h, format, flags, (void*)s);
    return s;
}


static struct gbm_surface *(*real_gbm_surface_create_with_modifiers)(
        struct gbm_device *, uint32_t w, uint32_t h, uint32_t fmt,
        const uint64_t *mods, unsigned int count);
static struct gbm_surface *(*real_gbm_surface_create_with_modifiers2)(
        struct gbm_device *, uint32_t w, uint32_t h, uint32_t fmt,
        const uint64_t *mods, unsigned int count, uint32_t flags);

struct gbm_surface *gbm_surface_create_with_modifiers(struct gbm_device *dev,
        uint32_t w, uint32_t h, uint32_t format,
        const uint64_t *mods, unsigned int count)
{
    if (!real_gbm_surface_create_with_modifiers)
        real_gbm_surface_create_with_modifiers =
            dlsym(RTLD_NEXT, "gbm_surface_create_with_modifiers");
    load_real();
    struct gbm_surface *s = real_gbm_surface_create_with_modifiers(
            dev, w, h, format, mods, count);
    if (s && !g.initialized) {
        g.surf = s; g.dev = dev;
        g.w = w; g.h = h; g.format = format;

        g.flags = (1 << 0) | (1 << 2);
    }
    fprintf(stderr, "glproxy: gbm_surface_create_with_modifiers %ux%u "
            "fmt=0x%x mods=%u -> %p\n", w, h, format, count, (void*)s);
    return s;
}

struct gbm_surface *gbm_surface_create_with_modifiers2(struct gbm_device *dev,
        uint32_t w, uint32_t h, uint32_t format,
        const uint64_t *mods, unsigned int count, uint32_t flags)
{
    if (!real_gbm_surface_create_with_modifiers2)
        real_gbm_surface_create_with_modifiers2 =
            dlsym(RTLD_NEXT, "gbm_surface_create_with_modifiers2");
    load_real();
    struct gbm_surface *s = real_gbm_surface_create_with_modifiers2(
            dev, w, h, format, mods, count, flags);
    if (s && !g.initialized) {
        g.surf = s; g.dev = dev;
        g.w = w; g.h = h; g.format = format; g.flags = flags;
    }
    fprintf(stderr, "glproxy: gbm_surface_create_with_modifiers2 %ux%u "
            "fmt=0x%x mods=%u flags=0x%x -> %p\n",
            w, h, format, count, flags, (void*)s);
    return s;
}

void gbm_surface_destroy(struct gbm_surface *s)
{
    load_real();
    if (g.initialized && s == g.surf) {
        for (int i = 0; i < 2; i++) if (g.bo[i]) real_gbm_bo_destroy(g.bo[i]);
        memset(&g, 0, sizeof(g));
    }
    real_gbm_surface_destroy(s);
}

struct gbm_bo *gbm_surface_lock_front_buffer(struct gbm_surface *s)
{
    if (!g.initialized || s != g.surf) {
        fprintf(stderr, "glproxy: lock_front_buffer: not init or wrong surf "
                "(init=%d, s=%p, g.surf=%p)\n", g.initialized, (void*)s, (void*)g.surf);
        return NULL;
    }
    return (g.front < 0) ? g.bo[g.back] : g.bo[g.front];
}

void gbm_surface_release_buffer(struct gbm_surface *s, struct gbm_bo *bo)
{

    (void)s; (void)bo;
}

int gbm_surface_has_free_buffers(struct gbm_surface *s)
{
    (void)s;
    return 1;
}
