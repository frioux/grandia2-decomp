#include "common.h"

typedef struct {
    f32 v[4];
} Vec4;

extern void movUpdateColors(void);
extern Vec4 movVertexColorScale[];

void movSetVertexColorScale(s32 unused, s32 index, f32 a, f32 b, f32 c, f32 d) {
    movVertexColorScale[index].v[3] = a;
    movVertexColorScale[index].v[0] = b;
    movVertexColorScale[index].v[1] = c;
    movVertexColorScale[index].v[2] = d;
    movUpdateColors();
}
