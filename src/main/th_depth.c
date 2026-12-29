/* The renderer: depth values. */
#include "th_render.h"

extern u32 thPolyVtxBufferUsed;
extern u8 thPolyVtxBuffer[];
extern void scePrintf(const char *, ...);

f32 thDepthBias(f32 z) {
    return z + 65535.0f;
}

/* The depth buffer value of a 2D sprite's z. */
f32 thInvDepth2D(f32 z) {
    if (z != 0.0f) {
        z = -(1.0f / z);
    } else {
        z = 0.0f;
    }
    /* both arms are the same; the disc still compares */
    if (z >= -30000.0f) {
        z += 65535.0f;
    } else {
        z += 65535.0f;
    }
    return z;
}

/* The depth buffer value of a view space z. */
f32 thInvDepth(f32 z) {
    z = z != 0.0f ? -(1.0f / z) : 0.0f;
    return z + 65535.0f;
}

/* Convert the depths of textured vertices; the first is also stored in *first. */
void thPointsInvDepth6(f32 *first, NJS_TEXTURE_VTX *v, s32 count) {
    s32 i;

    *first = v->z = thInvDepth(v->z);
    v++;
    for (i = 1; i < count; i++) {
        v->z = thInvDepth(v->z);
        v++;
    }
}

/* Convert the depths of untextured vertices. */
void thPointsInvDepth4(NJS_POLYGON_VTX *v, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, v++) {
        v->z = thInvDepth(v->z);
    }
}

/* Take size bytes of the frame's vertex buffer; halts when it is full. */
u8 *__th_get_polyvtx_buff_pt(u32 size) {
    u8 *start;
    u32 used = thPolyVtxBufferUsed;

    if ((used + size) > 0x1387F) {
        scePrintf(STR_003FDE40, used, size, 0x13880);
        for (;;) {
        }
    }
    start = &thPolyVtxBuffer[thPolyVtxBufferUsed];
    thPolyVtxBufferUsed += size;
    return start;
}
