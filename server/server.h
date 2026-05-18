#ifndef GLPROXY_SERVER_H
#define GLPROXY_SERVER_H
#include <stdint.h>

void glp_dispatch(uint16_t opcode, const void *payload, uint32_t len,
                  int fd_in, void *reply, uint32_t reply_cap,
                  uint32_t *reply_len);
void glp_dispatch_manual(uint16_t opcode, const void *payload, uint32_t len,
                         int fd_in, void *reply, uint32_t reply_cap,
                         uint32_t *reply_len);
void glp_log_unimpl(const char *name);
int  glp_egl_init(void);


int  glp_egl_make_thread_current(void);

int  glp_set_output_dmabuf(int fd, uint32_t w, uint32_t h,
                           uint32_t stride, uint32_t fourcc);

int  glp_present(void);


struct glp_create_image_dmabuf_args;
struct glp_create_image_reply;
void glp_image_create_dmabuf(const struct glp_create_image_dmabuf_args *a,
                             int fd_in, struct glp_create_image_reply *out);
void glp_image_destroy(uint64_t handle);
void glp_image_target_texture_2d(uint32_t target, uint64_t handle);
void glp_image_target_renderbuffer(uint32_t target, uint64_t handle);


int glp_query_dmabuf_formats(int max, int32_t *out_formats);
int glp_query_dmabuf_modifiers(uint32_t format, int max,
                               uint64_t *out_mods, uint8_t *out_ext);

#endif
