#include "common.h"

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} TexVertex;

extern TexVertex *D_0023A3D4;

/* draws the picture of texture 0x1002 near the lower right corner */
void func_001FAAF8(void) {
    TexVertex *v = D_0023A3D4;

    v[0].x = 420.0f;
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
    v[2].x = 676.0f;
    v[2].y = 410.0f;
    v[2].z = 1.0f;
    v[2].u = 1.0f;
    v[2].v = 0.0f;
    v[2].color = 0xFFFFFFFF;
    v[3].x = 676.0f;
    v[3].y = 442.0f;
    v[3].z = 1.0f;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    v[3].color = 0xFFFFFFFF;
    (*(void (**)(TexVertex *, s32, s32, s32)) 0x10061C)(v, 4, 0x1002, 0);
}
