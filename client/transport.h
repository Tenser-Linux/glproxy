#ifndef GLPROXY_CLIENT_TRANSPORT_H
#define GLPROXY_CLIENT_TRANSPORT_H
#include <stdint.h>
#include <stddef.h>

void glp_send_cmd(uint16_t opcode, uint16_t flags,
                  const void *payload, uint32_t len);


uint32_t glp_call(uint16_t opcode, const void *payload, uint32_t len,
                  void *reply_buf, uint32_t reply_cap);


uint32_t glp_call_fd(uint16_t opcode, int fd, const void *payload, uint32_t len,
                     void *reply_buf, uint32_t reply_cap);
void glp_not_implemented(const char *name);

#endif
