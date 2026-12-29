#include "common.h"

void func_00256B20(void) {
}

void func_00256B28(void) {
}

void func_00256B30(void) {
}

typedef struct {
    f32 v[4];
} Vec4;

extern void movUpdateColors(void);
extern Vec4 movVertexColor[];

void movSetVertexColor(s32 unused, s32 index, f32 a, f32 b, f32 c, f32 d) {
    movVertexColor[index].v[3] = a;
    movVertexColor[index].v[0] = b;
    movVertexColor[index].v[1] = c;
    movVertexColor[index].v[2] = d;
    movUpdateColors();
}
