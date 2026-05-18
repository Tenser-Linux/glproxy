

#ifndef GL_PIXEL_SIZE_H
#define GL_PIXEL_SIZE_H
#include <stddef.h>

static inline size_t glp_components(unsigned format)
{
    switch (format) {
    case 0x1903 :
    case 0x8D94 :
    case 0x1906 :
    case 0x1909 :
    case 0x1902 :
    case 0x1901 :
        return 1;
    case 0x8227 :
    case 0x8228 :
    case 0x190A :
    case 0x84F9 :
        return 2;
    case 0x1907 :
    case 0x8D98 :
    case 0x80E0 :
        return 3;
    case 0x1908 :
    case 0x8D99 :
    case 0x80E1 :
        return 4;
    default: return 0;
    }
}

static inline size_t glp_bytes_per_pixel(unsigned format, unsigned type)
{

    switch (type) {
    case 0x8033 :
    case 0x8034 :
    case 0x8363 :
    case 0x8035 :
    case 0x8366 :
        return 2;
    case 0x8368 :
    case 0x84FA :
    case 0x8C3B :
    case 0x8C3E :
        return 4;
    case 0x8DAD :
        return 8;
    }
    size_t comps = glp_components(format);
    if (!comps) return 0;
    switch (type) {
    case 0x1400 :
    case 0x1401 :
        return comps * 1;
    case 0x1402 :
    case 0x1403 :
    case 0x140B :
    case 0x8D61 :
        return comps * 2;
    case 0x1404 :
    case 0x1405 :
    case 0x1406 :
        return comps * 4;
    }
    return 0;
}


static inline size_t glp_get_pname_count(unsigned pname)
{
    switch (pname) {

    case 0x0BA2 :
    case 0x0C10 :
    case 0x0C22 :
    case 0x0C23 :
    case 0x0D6A :
        return 4;

    case 0x0D3A :
    case 0x0B70 :
    case 0x846D :
    case 0x846E :
        return 2;


    default: return 1;
    }
}

#endif
