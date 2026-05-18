

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <math.h>
#include <time.h>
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
#define OP_glDrawArrays             40
#define OP_glEnableVertexAttribArray 43
#define OP_glGenBuffers             49
#define OP_glGetAttribLocation      57
#define OP_glGetProgramiv           64
#define OP_glGetProgramInfoLog      65
#define OP_glGetShaderiv            67
#define OP_glGetShaderInfoLog       68
#define OP_glGetUniformLocation     76
#define OP_glLinkProgram            89
#define OP_glShaderSource           98
#define OP_glUniformMatrix4fv      129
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
static void sa(const void *b, size_t n){const char*p=b;while(n){ssize_t r=send(g_sock,p,n,MSG_NOSIGNAL);if(r<=0){perror("send");exit(1);}p+=r;n-=r;}}
static void ra(void *b, size_t n){char*p=b;while(n){ssize_t r=recv(g_sock,p,n,MSG_WAITALL);if(r<=0){perror("recv");exit(1);}p+=r;n-=r;}}
static void send_cmd(uint16_t op, const void *p, uint32_t n){struct cmd_hdr h={op,0,n};sa(&h,sizeof(h));if(n)sa(p,n);}
static uint32_t call_cmd(uint16_t op, const void *p, uint32_t n, void *r, uint32_t cap){
    struct cmd_hdr h={op,EXPECTS_REPLY,n};sa(&h,sizeof(h));if(n)sa(p,n);
    struct reply_hdr rh; ra(&rh,sizeof(rh));
    if(rh.len>cap){fprintf(stderr,"reply too big\n");exit(1);}
    if(rh.len)ra(r,rh.len); return rh.len;
}
static void send_with_fd(uint16_t op, int fd, const void *p, uint32_t n){
    struct cmd_hdr h={op,EXPECTS_REPLY|HAS_FD,n};
    struct iovec iov[2]={{&h,sizeof(h)},{(void*)p,n}};
    char cb[CMSG_SPACE(sizeof(int))];
    struct msghdr m={.msg_iov=iov,.msg_iovlen=n?2:1,.msg_control=cb,.msg_controllen=sizeof(cb)};
    struct cmsghdr *c=CMSG_FIRSTHDR(&m);
    c->cmsg_level=SOL_SOCKET;c->cmsg_type=SCM_RIGHTS;c->cmsg_len=CMSG_LEN(sizeof(int));
    memcpy(CMSG_DATA(c),&fd,sizeof(int));
    if(sendmsg(g_sock,&m,MSG_NOSIGNAL)<0){perror("sendmsg");exit(1);}
    struct reply_hdr rh; ra(&rh,sizeof(rh));
    int32_t rc=-1; if(rh.len)ra(&rc,rh.len);
    if(rc!=0)fprintf(stderr,"set_output rc=%d\n",rc);
}

static uint32_t gl_create_shader(uint32_t type){uint32_t o=0;call_cmd(OP_glCreateShader,&type,4,&o,4);return o;}
static void gl_shader_source(uint32_t s,const char *src){
    uint32_t l=(uint32_t)strlen(src),total=12+l;char *b=malloc(total);
    memcpy(b,&s,4);uint32_t one=1;memcpy(b+4,&one,4);memcpy(b+8,&l,4);memcpy(b+12,src,l);
    send_cmd(OP_glShaderSource,b,total);free(b);
}
static void gl_compile_shader(uint32_t s){send_cmd(OP_glCompileShader,&s,4);}
static int32_t gl_get_shader_iv(uint32_t s,uint32_t pn){uint32_t a[2]={s,pn};int32_t v=0;call_cmd(OP_glGetShaderiv,a,8,&v,4);return v;}
static int32_t gl_get_program_iv(uint32_t s,uint32_t pn){uint32_t a[2]={s,pn};int32_t v=0;call_cmd(OP_glGetProgramiv,a,8,&v,4);return v;}
static void gl_get_shader_info_log(uint32_t s,int32_t bs,char *out){
    uint32_t a[2]={s,(uint32_t)bs};char *r=malloc(4+bs);call_cmd(OP_glGetShaderInfoLog,a,8,r,4+bs);
    int32_t n;memcpy(&n,r,4);if(n>0)memcpy(out,r+4,n);out[(n>0&&n<bs)?n:0]=0;free(r);
}
static uint32_t gl_create_program(void){uint32_t o=0;call_cmd(OP_glCreateProgram,NULL,0,&o,4);return o;}
static void gl_attach_shader(uint32_t p,uint32_t s){uint32_t a[2]={p,s};send_cmd(OP_glAttachShader,a,8);}
static void gl_link_program(uint32_t p){send_cmd(OP_glLinkProgram,&p,4);}
static void gl_use_program(uint32_t p){send_cmd(OP_glUseProgram,&p,4);}
static int32_t gl_get_attrib_location(uint32_t p,const char *n){
    uint32_t l=strlen(n)+1,t=4+l;char *b=malloc(t);memcpy(b,&p,4);memcpy(b+4,n,l);
    int32_t loc=-1;call_cmd(OP_glGetAttribLocation,b,t,&loc,4);free(b);return loc;
}
static int32_t gl_get_uniform_location(uint32_t p,const char *n){
    uint32_t l=strlen(n)+1,t=4+l;char *b=malloc(t);memcpy(b,&p,4);memcpy(b+4,n,l);
    int32_t loc=-1;call_cmd(OP_glGetUniformLocation,b,t,&loc,4);free(b);return loc;
}
static uint32_t gl_gen_buffer(void){uint32_t n=1,id=0;call_cmd(OP_glGenBuffers,&n,4,&id,4);return id;}
static void gl_bind_buffer(uint32_t t,uint32_t b){uint32_t a[2]={t,b};send_cmd(OP_glBindBuffer,a,8);}
static void gl_buffer_data(uint32_t target,int64_t size,const void *data,uint32_t usage){
    uint32_t hsz=16,total=hsz+(data?(uint32_t)size:0);char *b=malloc(total);
    memcpy(b,&target,4);memcpy(b+4,&size,8);memcpy(b+12,&usage,4);
    if(data)memcpy(b+hsz,data,(size_t)size);send_cmd(OP_glBufferData,b,total);free(b);
}
static void gl_vertex_attrib_pointer(uint32_t i,int32_t s,uint32_t t,uint8_t n,int32_t st,uint64_t p){
    struct __attribute__((packed)){uint32_t i;int32_t s;uint32_t t;uint8_t n;int32_t st;uint64_t p;}
    a={i,s,t,n,st,p};send_cmd(OP_glVertexAttribPointer,&a,sizeof(a));
}
static void gl_enable_vap(uint32_t i){send_cmd(OP_glEnableVertexAttribArray,&i,4);}
static void gl_clear_color(float r,float g,float b,float a){float c[4]={r,g,b,a};send_cmd(OP_glClearColor,c,16);}
static void gl_clear(uint32_t m){send_cmd(OP_glClear,&m,4);}
static void gl_viewport(int32_t x,int32_t y,int32_t w,int32_t h){int32_t a[4]={x,y,w,h};send_cmd(OP_glViewport,a,16);}
static void gl_draw_arrays(uint32_t mode,int32_t f,int32_t c){int32_t a[3]={(int32_t)mode,f,c};send_cmd(OP_glDrawArrays,a,12);}
static void gl_uniform_matrix4fv(int32_t loc, int32_t count, uint8_t transpose, const float *m){
    uint32_t hsz=12, mb=(uint32_t)count*16*4, total=hsz+mb;
    char *b=malloc(total);
    memcpy(b,&loc,4); memcpy(b+4,&count,4);
    uint32_t t=transpose?1:0; memcpy(b+8,&t,4);
    if(mb) memcpy(b+hsz,m,mb);
    send_cmd(OP_glUniformMatrix4fv,b,total); free(b);
}
static void glp_present(void){int32_t r=-1;call_cmd(OP_glp_present,NULL,0,&r,4);}


static const char *VS =
    "#version 300 es\n"
    "in vec2 pos;\n"
    "uniform mat4 uMVP;\n"
    "void main() { gl_Position = uMVP * vec4(pos, 0.0, 1.0); }\n";


static const char *FS =
    "#version 300 es\n"
    "precision mediump float;\n"
    "out vec4 frag;\n"
    "void main() {\n"
    "  vec4 c = vec4(1.0, 0.4, 0.0, 1.0);\n"
    "  frag = vec4(c.a, c.b, c.g, c.r);\n"
    "}\n";

static uint32_t compile_shader(uint32_t type, const char *src, const char *label){
    uint32_t s = gl_create_shader(type);
    gl_shader_source(s, src); gl_compile_shader(s);
    if (!gl_get_shader_iv(s, GL_COMPILE_STATUS)) {
        int32_t ll = gl_get_shader_iv(s, GL_INFO_LOG_LENGTH);
        char *log = calloc(1, ll + 1);
        gl_get_shader_info_log(s, ll, log);
        fprintf(stderr, "%s compile failed: %s\n", label, log);
        exit(1);
    }
    return s;
}


static void rot_z_aspect(float angle, float aspect, float out[16]) {
    float ca = cosf(angle), sa = sinf(angle);

    float inv = 1.0f / aspect;
    out[ 0] =  ca * inv; out[ 1] =  sa; out[ 2] = 0; out[ 3] = 0;
    out[ 4] = -sa * inv; out[ 5] =  ca; out[ 6] = 0; out[ 7] = 0;
    out[ 8] =  0;        out[ 9] =  0;  out[10] = 1; out[11] = 0;
    out[12] =  0;        out[13] =  0;  out[14] = 0; out[15] = 1;
}

static double now_seconds(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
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
    fprintf(stderr, "panel %ux%u@%u\n", W, H, mode.vrefresh);

    int hp = open("/dev/dma_heap/system", O_RDWR);
    struct dma_heap_allocation_data ad = { .len = size, .fd_flags = O_RDWR | O_CLOEXEC };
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

    uint32_t vs = compile_shader(GL_VERTEX_SHADER,   VS, "VS");
    uint32_t fs = compile_shader(GL_FRAGMENT_SHADER, FS, "FS");
    uint32_t prog = gl_create_program();
    gl_attach_shader(prog, vs); gl_attach_shader(prog, fs);
    gl_link_program(prog);
    if (!gl_get_program_iv(prog, GL_LINK_STATUS)) { fprintf(stderr,"link failed\n"); return 1; }
    int32_t pos_loc = gl_get_attrib_location(prog, "pos");
    int32_t mvp_loc = gl_get_uniform_location(prog, "uMVP");
    fprintf(stderr, "attrib pos=%d  uniform uMVP=%d\n", pos_loc, mvp_loc);

    float verts[] = {  0.0f,  0.6f,
                      -0.6f, -0.6f,
                       0.6f, -0.6f };
    uint32_t vbo = gl_gen_buffer();
    gl_bind_buffer(GL_ARRAY_BUFFER, vbo);
    gl_buffer_data(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    gl_vertex_attrib_pointer(pos_loc, 2, GL_FLOAT, GL_FALSE, 0, 0);
    gl_enable_vap(pos_loc);


    uint32_t handle = 0;
    drmPrimeFDToHandle(drm, dmafd, &handle);
    uint32_t hs[4] = { handle }, ps[4] = { stride }, of[4] = { 0 };
    uint32_t fb = 0;
    if (drmModeAddFB2(drm, W, H, DRM_FORMAT_ABGR8888, hs, ps, of, &fb, 0) < 0) {
        perror("AddFB2"); return 1;
    }

    gl_viewport(0, 0, W, H);
    gl_use_program(prog);

    double start = now_seconds();
    int frames = 0;
    float aspect = (float)W / (float)H;
    while (now_seconds() - start < 8.0) {
        float t = (float)(now_seconds() - start);
        float angle = t * 1.5f;
        float m[16];
        rot_z_aspect(angle, aspect, m);
        gl_uniform_matrix4fv(mvp_loc, 1, 0, m);

        gl_clear_color(0.05f, 0.0f, 0.0f, 0.0f);
        gl_clear(GL_COLOR_BUFFER_BIT);
        gl_draw_arrays(GL_TRIANGLES, 0, 3);
        glp_present();

        if (drmModeSetCrtc(drm, crtc_id, fb, 0, 0,
                           &conn->connector_id, 1, &mode) < 0) {
            perror("SetCrtc"); return 1;
        }
        frames++;
    }
    double elapsed = now_seconds() - start;
    fprintf(stderr, "%d frames in %.2fs = %.1f fps (single-buffer, will tear)\n",
            frames, elapsed, frames / elapsed);

    drmModeRmFB(drm, fb);
    drmDropMaster(drm);
    return 0;
}
