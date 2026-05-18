

#ifndef GLP_EXT_H
#define GLP_EXT_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


int glp_set_output_dmabuf(int fd, uint32_t width, uint32_t height,
                          uint32_t stride, uint32_t fourcc);


int glp_present(void);


int glp_set_panel_swizzle(int identity);

#ifdef __cplusplus
}
#endif

#endif
