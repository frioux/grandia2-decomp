#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} TexVertex;
extern TexVertex *gFieldWorkBuffer;

/* Draws the 256 by 32 picture near the bottom of the screen. */
void FieldDrawLoadingSign(void) {
    f32 right;
    TexVertex *v = gFieldWorkBuffer;

    v[0].x = 420.0f;
    right = 676.0f;
    v[0].y = 410.0f;
    v[0].z = 1.0f;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].color = 0xFFFFFFFF;
    v[1].x = 420.0f;
    v[1].y = 442.0f;
    v[1].z = 1.0f;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[1].color = 0xFFFFFFFF;
    v[2].x = right;
    v[2].y = 410.0f;
    v[2].z = 1.0f;
    v[2].u = 1.0f;
    v[2].v = 0.0f;
    v[2].color = 0xFFFFFFFF;
    v[3].x = right;
    v[3].y = 442.0f;
    v[3].z = 1.0f;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    v[3].color = 0xFFFFFFFF;
    ((void (*)(TexVertex *, s32, s32, s32))(*(s32 *)njDrawTextureSlot))(v, 4, 0x1002, 0);
}
