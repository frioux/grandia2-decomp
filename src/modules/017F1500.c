#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_017F1500(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 v34;
    v30 = M(s32, a0, 0x10);
    v34 = 0;
    njPushMatrixEx();
    while (v34 < M(s32, a1, 0xc) && v30 >= 0) {
        v10[0] = ((((f32)v34) / ((f32)((u32)(M(s32, a1, 0xc))))) * 2e+01f);
        *(s32 *)&v10[1] = 0;
        *(s32 *)&v10[2] = 0;
        njUnitMatrix(0);
        njRotateZ(0, ((struct { u8 pad[228]; struct { s32 a; } e[1]; } *)a0)->e[v30].a);
        njCalcPoint(0, ((u8 *)v10), ((u8 *)v20));
        njUnitMatrix(0);
        njRotateX(0, ((struct { u8 pad[36]; struct { s32 a; } e[1]; } *)a0)->e[v30].a);
        njCalcPoint(0, ((u8 *)v20), ((u8 *)v10));
        njUnitMatrix(0);
        njRotateY(0, ((struct { u8 pad[132]; struct { s32 a; } e[1]; } *)a0)->e[v30].a);
        njCalcPoint(0, ((u8 *)v10), ((u8 *)v20));
        *(f32 *)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]) = (((struct { u8 pad[0x144]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a + v20[0]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x4) = (((struct { u8 pad[0x148]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a + v20[1]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x8) = (((struct { u8 pad[0x14c]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a + v20[2]);
        v34 = (v34 + 1);
        *(f32 *)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]) = (((struct { u8 pad[0x144]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a - v20[0]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x4) = (((struct { u8 pad[0x148]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a - v20[1]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x8) = (((struct { u8 pad[0x14c]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a - v20[2]);
        v34 = (v34 + 1);
        v30 = (v30 - 1);
    }
    v30 = 23;
    while (v34 < M(s32, a1, 0xc)) {
        v10[0] = ((((f32)v34) / ((f32)((u32)(M(s32, a1, 0xc))))) * 2e+01f);
        *(s32 *)&v10[1] = 0;
        *(s32 *)&v10[2] = 0;
        njUnitMatrix(0);
        njRotateZ(0, ((struct { u8 pad[228]; struct { s32 a; } e[1]; } *)a0)->e[v30].a);
        njCalcPoint(0, ((u8 *)v10), ((u8 *)v20));
        njUnitMatrix(0);
        njRotateX(0, ((struct { u8 pad[36]; struct { s32 a; } e[1]; } *)a0)->e[v30].a);
        njCalcPoint(0, ((u8 *)v20), ((u8 *)v10));
        njUnitMatrix(0);
        njRotateY(0, ((struct { u8 pad[132]; struct { s32 a; } e[1]; } *)a0)->e[v30].a);
        njCalcPoint(0, ((u8 *)v10), ((u8 *)v20));
        *(f32 *)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]) = (((struct { u8 pad[0x144]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a + v20[0]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x4) = (((struct { u8 pad[0x148]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a + v20[1]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x8) = (((struct { u8 pad[0x14c]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a + v20[2]);
        v34 = (v34 + 1);
        *(f32 *)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]) = (((struct { u8 pad[0x144]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a - v20[0]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x4) = (((struct { u8 pad[0x148]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a - v20[1]);
        M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)(*(s32 *)a1))[v34]), 0x8) = (((struct { u8 pad[0x14c]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v30].a - v20[2]);
        v34 = (v34 + 1);
        v30 = (v30 - 1);
    }
    njPopMatrixEx();
}
