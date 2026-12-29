/* score 7145 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 colour;
} S220418Vertex;
typedef struct  {
    u8 pad0[8];
    f32 width;
    f32 scale;
    f32 rotation;
    f32 x;
    f32 y;
    s32 texture0;
    s32 texture1;
    s32 texture2;
    s32 texture3;
} S220418;
extern S220418Vertex *gFieldWorkBuffer;
extern void MtxSinCos();
extern s32 func_002220D8(void);

void func_00220EA0(S220418 *obj) {
    S220418Vertex *first;
    S220418Vertex *second;
    S220418Vertex *third;
    S220418Vertex *fourth;
    S220418Vertex *p;
    f32 x;
    f32 y;
    f32 x0;
    f32 y0;
    f32 cx;
    f32 cy;
    f32 scale;
    f32 u;
    f32 z;
    f32 angle;
    f32 sine[1];
    f32 cosine[1];
    f32 px;
    f32 py;
    s32 turn;
    s32 i;
    u16 temp_new;
    cx = 320.0f;
    cy = 240.0f;
    x0 = obj->x - cx;
    y0 = obj->y - cy;
    angle = (s32) ((obj->rotation * 65536.0) / 360.0);
    scale = obj->scale;
    p = gFieldWorkBuffer;
    (*((void (**)(s32)) njTextureClampSlot))(1);
    z = 1.0f / obj->width;
    x = x0;
    y = obj->y - cy;
    u = 0.0f;
    p = gFieldWorkBuffer;
    turn = angle;
    first = p;
    for (i = 1; i >= 0; i--) {
        p[0].x = x;
        p[0].y = y;
        p[0].z = z;
        p[0].u = u;
        p[0].v = 0.0f;
        p[0].colour = -1;
        p[1].x = x;
        p[1].y = y + 512.0f;
        p[1].z = z;
        p[1].u = u;
        p[1].v = 1.0f;
        p[1].colour = -1;
        x += 512.0f;
        u += 1.0f;
        p += 2;
    }
    x = x0 + 512.0f;
    y = y0;
    u = 0.0f;
    p = p;
    second = p;
    for (i = 1; i >= 0; i--) {
        p[0].x = x;
        p[0].y = y;
        p[0].z = z;
        p[0].u = u;
        p[0].v = 0.0f;
        p[0].colour = -1;
        p[1].x = x;
        p[1].y = y + 512.0f;
        p[1].z = z;
        p[1].u = u;
        p[1].v = 1.0f;
        p[1].colour = -1;
        x += 128.0f;
        u += 1.0f;
        p += 2;
    }
    y = y0 + 512.0f;
    u = 0.0f;
    p = p;
    third = p;
    x = x0;
    for (i = 1; i >= 0; i--) {
        p[0].x = x;
        p[0].y = y;
        p[0].z = z;
        p[0].u = u;
        p[0].v = 0.0f;
        p[0].colour = -1;
        p[1].x = x;
        p[1].y = y + 512.0f;
        p[1].z = z;
        p[1].u = u;
        p[1].v = 1.0f;
        p[1].colour = -1;
        x += 512.0f;
        u += 1.0f;
        p += 2;
    }
    x = x0 + 512.0f;
    y = y0 + 512.0f;
    u = 0.0f;
    p = p;
    fourth = p;
    for (i = 1; i >= 0; i--) {
        p[0].x = x;
        p[0].y = y;
        p[0].z = z;
        p[0].u = u;
        p[0].v = 0.0f;
        p[0].colour = -1;
        p[1].x = x;
        p[1].y = y + 512.0f;
        p[1].z = z;
        p[1].u = u;
        p[1].v = 1.0f;
        p[1].colour = -1;
        x += 128.0f;
        u += 1.0f;
        p += 2;
    }
    temp_new = px * sine[0];
    do {
    }
    while (0);
    for (i = 0; i < 16; i++) {
        px = gFieldWorkBuffer[i].x;
        py = gFieldWorkBuffer[i].y;
        MtxSinCos(turn, sine);
        px *= scale;
        py *= scale;
        gFieldWorkBuffer[i].x = ((px * cosine[0]) + (py * (-sine[0]))) + cx;
        gFieldWorkBuffer[i].y = (temp_new + (py * cosine[0])) + cy;
    }
    if (func_002220D8() != 0) {
        njFogDisable();
    }
    (*((void (**)(S220418Vertex *, s32, s32, s32)) njDrawTextureSlot))(first, 4, obj->texture0, 0);
    (*((void (**)(S220418Vertex *, s32, s32, s32)) njDrawTextureSlot))(second, 4, obj->texture1, 0);
    (*((void (**)(S220418Vertex *, s32, s32, s32)) njDrawTextureSlot))(third, 4, obj->texture2, 0);
    (*((void (**)(S220418Vertex *, s32, s32, s32)) njDrawTextureSlot))(fourth, 4, obj->texture3, 0);
    if (func_002220D8() != 0) {
        njFogEnable();
    }
    (*((void (**)(s32)) njTextureClampSlot))(0);
}
