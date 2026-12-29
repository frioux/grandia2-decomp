#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern s32 func_01653170(s32);

void func_01652210(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    s32 v20[4];
    f32 v30[4];
    u8 v40[0x40];
    s32 v80;
    s32 v84;
    s32 v88;
    s32 v8C;
    s32 v90;
    s32 v94;
    s32 v98;
    s32 pad9C;
    u8 vA0[0x40];
    u8 vE0[0x40];
    u8 v120[0x40];
    u8 v160[0x40];
    u8 v1A0[0x40];
    u8 v1E0[0x40];
    u8 v220[0x40];
    s32 v260;
    s32 v264;
    s32 v268;
    s32 v26C;
    s32 v270;
    s32 v274;
    s32 v278;
    s32 v27C;
    s32 v280;
    s32 v284;
    s32 v288;
    s32 v28C;
    s32 v290;
    s32 v294;
    s32 v298;
    s32 v29C;
    s32 v2A0;
    vC = (a0 + 48);
    v8 = (((((M(s32, vC, 0x10)) + 1) * (M(s32, vC, 0x10))) / 2) + ({ (M(s32, vC, 0x10)) + 1; }));
    v4 = func_0010F410((v8 * 12));
    v8C = 0;
    *(s32 *)((u8 *)&((struct { u8 b[12]; } *)v4)[v8C]) = 0;
    M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)v4)[v8C]), 0x4) = M(f32, vC, 0x14);
    M(s32, (s32)((u8 *)&((struct { u8 b[12]; } *)v4)[v8C]), 0x8) = 0;
    v8C = (v8C + 1);
    v84 = (0x4000 / (M(s32, vC, 0x10)));
    v88 = 1;
    v10 = 1;
    while (!(v10 > M(s32, vC, 0x10))) {
        *(Block12 *)((u8 *)v20) = *(Block12 *)v4;
        njUnitMatrix(((u8 *)v40));
        njRotateX(((u8 *)v40), (v84 * v10));
        njCalcVector(((u8 *)v40), ((u8 *)v20), ((u8 *)v30));
        v80 = (0x4000 / v88);
        v14 = 0;
        while (!(v14 > v88)) {
            *(f32 *)((u8 *)&((struct { u8 b[12]; } *)v4)[v8C]) = (njCos((v80 * v14)) * v30[2]);
            M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)v4)[v8C]), 0x4) = v30[1];
            M(f32, (s32)((u8 *)&((struct { u8 b[12]; } *)v4)[v8C]), 0x8) = (njSin((v80 * v14)) * v30[2]);
            v8C = (v8C + 1);
            v14 = (v14 + 1);
        }
        v88 = (v88 + 1);
        v10 = (v10 + 1);
    }
    M(s32, a0, 0x194) = (((M(s32, vC, 0x10)) * (M(s32, vC, 0x10))) * 8);
    M(s32, a0, 0x190) = func_0010F410(((M(s32, a0, 0x194)) * 140));
    v98 = 1;
    v88 = M(s32, a0, 0x190);
    v90 = 0;
    while (v90 < M(s32, vC, 0x10)) {
        v94 = (((v90 + 1) * v90) / 2);
        v80 = 0;
        while (v80 < v98) {
            v8C = (v88 + 104);
            *(Block12 *)v8C = *(Block12 *)(s32)((u8 *)&((struct { u8 b[12]; } *)v4)[(v94 + v80)]);
            v8C = (v8C + 12);
            *(Block12 *)v8C = *(Block12 *)(s32)((u8 *)&((struct { u8 b[12]; } *)v4)[((v94 + v80) + v98)]);
            v8C = (v8C + 12);
            *(Block12 *)v8C = *(Block12 *)((s32)((u8 *)&((struct { u8 b[12]; } *)v4)[((v94 + v80) + v98)]) + 12);
            func_01653170(v88);
            v88 = (v88 + 140);
            v80 = (v80 + 1);
        }
        v80 = 0;
        while ((v98 - 1) > v80) {
            v8C = (v88 + 104);
            *(Block12 *)v8C = *(Block12 *)(s32)((u8 *)&((struct { u8 b[12]; } *)v4)[(v94 + v80)]);
            v8C = (v8C + 12);
            *(Block12 *)v8C = *(Block12 *)((s32)((u8 *)&((struct { u8 b[12]; } *)v4)[((v94 + v80) + v98)]) + 12);
            v8C = (v8C + 12);
            *(Block12 *)v8C = *(Block12 *)((s32)((u8 *)&((struct { u8 b[12]; } *)v4)[(v94 + v80)]) + 12);
            func_01653170(v88);
            v88 = (v88 + 140);
            v80 = (v80 + 1);
        }
        v98 = (v98 + 1);
        v90 = (v90 + 1);
    }
    njUnitMatrix(((u8 *)vA0));
    njRotateY(((u8 *)vA0), 0x4000);
    njUnitMatrix(((u8 *)vE0));
    njRotateY(((u8 *)vE0), 0x8000);
    njUnitMatrix(((u8 *)v120));
    njRotateY(((u8 *)v120), 0xc000);
    njUnitMatrix(((u8 *)v160));
    njRotateXYZ(((u8 *)v160), 0x8000, 0, 0);
    njUnitMatrix(((u8 *)v1A0));
    njRotateXYZ(((u8 *)v1A0), 0x8000, 0x4000, 0);
    njUnitMatrix(((u8 *)v1E0));
    njRotateXYZ(((u8 *)v1E0), 0x8000, 0x8000, 0);
    njUnitMatrix(((u8 *)v220));
    njRotateXYZ(((u8 *)v220), 0x8000, 0xc000, 0);
    v2A0 = ((M(s32, a0, 0x194)) / 8);
    v280 = M(s32, a0, 0x190);
    v284 = (s32)((u8 *)&((struct { u8 b[140]; } *)(M(s32, a0, 0x190)))[v2A0]);
    v288 = (s32)((u8 *)&((struct { u8 b[0x118]; } *)(M(s32, a0, 0x190)))[v2A0]);
    v28C = (s32)((u8 *)&((struct { u8 b[0x1a4]; } *)(M(s32, a0, 0x190)))[v2A0]);
    v290 = (s32)((u8 *)&((struct { u8 b[0x230]; } *)(M(s32, a0, 0x190)))[v2A0]);
    v294 = (s32)((u8 *)&((struct { u8 b[0x2bc]; } *)(M(s32, a0, 0x190)))[v2A0]);
    v298 = (s32)((u8 *)&((struct { u8 b[0x348]; } *)(M(s32, a0, 0x190)))[v2A0]);
    v29C = (s32)((u8 *)&((struct { u8 b[0x3d4]; } *)(M(s32, a0, 0x190)))[v2A0]);
    v10 = 0;
    while (v10 < v2A0) {
        *(f32 *)v280 = M(f32, v280, 0x4) = M(f32, v280, 0x8) = 0.0f;
        *(f32 *)v284 = M(f32, v284, 0x4) = M(f32, v284, 0x8) = 0.0f;
        *(f32 *)v288 = M(f32, v288, 0x4) = M(f32, v288, 0x8) = 0.0f;
        *(f32 *)v28C = M(f32, v28C, 0x4) = M(f32, v28C, 0x8) = 0.0f;
        *(f32 *)v290 = M(f32, v290, 0x4) = M(f32, v290, 0x8) = 0.0f;
        *(f32 *)v294 = M(f32, v294, 0x4) = M(f32, v294, 0x8) = 0.0f;
        *(f32 *)v298 = M(f32, v298, 0x4) = M(f32, v298, 0x8) = 0.0f;
        *(f32 *)v29C = M(f32, v29C, 0x4) = M(f32, v29C, 0x8) = 0.0f;
        v260 = (v280 + 92);
        v264 = (v284 + 92);
        v268 = (v288 + 92);
        v26C = (v28C + 92);
        v270 = (v290 + 92);
        v274 = (v294 + 92);
        v278 = (v298 + 92);
        v27C = (v29C + 92);
        njCalcVector(((u8 *)vA0), v260, v264);
        njCalcVector(((u8 *)vE0), v260, v268);
        njCalcVector(((u8 *)v120), v260, v26C);
        njCalcVector(((u8 *)v160), v260, v270);
        njCalcVector(((u8 *)v1A0), v260, v274);
        njCalcVector(((u8 *)v1E0), v260, v278);
        njCalcVector(((u8 *)v220), v260, v27C);
        v260 = (v260 + 12);
        v264 = (v264 + 12);
        v268 = (v268 + 12);
        v26C = (v26C + 12);
        v270 = (v270 + 12);
        v274 = (v274 + 12);
        v278 = (v278 + 12);
        v27C = (v27C + 12);
        njCalcVector(((u8 *)vA0), v260, v264);
        njCalcVector(((u8 *)vE0), v260, v268);
        njCalcVector(((u8 *)v120), v260, v26C);
        njCalcVector(((u8 *)v160), v260, v270);
        njCalcVector(((u8 *)v1A0), v260, v274);
        njCalcVector(((u8 *)v1E0), v260, v278);
        njCalcVector(((u8 *)v220), v260, v27C);
        v260 = (v260 + 12);
        v264 = (v264 + 12);
        v268 = (v268 + 12);
        v26C = (v26C + 12);
        v270 = (v270 + 12);
        v274 = (v274 + 12);
        v278 = (v278 + 12);
        v27C = (v27C + 12);
        njCalcVector(((u8 *)vA0), v260, v264);
        njCalcVector(((u8 *)vE0), v260, v268);
        njCalcVector(((u8 *)v120), v260, v26C);
        njCalcVector(((u8 *)v160), v260, v270);
        njCalcVector(((u8 *)v1A0), v260, v274);
        njCalcVector(((u8 *)v1E0), v260, v278);
        njCalcVector(((u8 *)v220), v260, v27C);
        v260 = (v260 + 12);
        v264 = (v264 + 12);
        v268 = (v268 + 12);
        v26C = (v26C + 12);
        v270 = (v270 + 12);
        v274 = (v274 + 12);
        v278 = (v278 + 12);
        v27C = (v27C + 12);
        njCalcVector(((u8 *)vA0), v260, v264);
        njCalcVector(((u8 *)vE0), v260, v268);
        njCalcVector(((u8 *)v120), v260, v26C);
        njCalcVector(((u8 *)v160), v260, v270);
        njCalcVector(((u8 *)v1A0), v260, v274);
        njCalcVector(((u8 *)v1E0), v260, v278);
        njCalcVector(((u8 *)v220), v260, v27C);
        v280 = (v280 + 140);
        v284 = (v284 + 140);
        v288 = (v288 + 140);
        v28C = (v28C + 140);
        v290 = (v290 + 140);
        v294 = (v294 + 140);
        v298 = (v298 + 140);
        v29C = (v29C + 140);
        v10 = (v10 + 1);
    }
    BattleFree(v4);
}
