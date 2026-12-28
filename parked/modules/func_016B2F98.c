/* score 110: one extra nop at the top of the inner loop */
#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100588[];
extern u8 D_00100630[];
extern u8 D_00100980[];
extern u8 D_00100A14[];
extern u8 D_00100A24[];
extern u8 D_001080E8[];

void func_016B2F98(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x14);
    (*(s32 (**)(s32))D_00100A14)((v4 + 20));
    (*(s32 (**)(s32))D_00100A24)(0);
    (*(s32 (**)(s32, s32, s32))D_00100630)((v4 + 0x10b8), 4, 1);
    v10 = 0;
    while (v10 < 2) {
        switch (v10) {
        case 0:
            v8 = (v4 + 248);
            vC = (v4 + 0x8d8);
            break;
        case 1:
            v8 = (v4 + 0x8d8);
            vC = (v4 + 0x10b8);
            break;
        }
        loop:
            if (M(s32, v8, 0x70)) {
                (*(s32 (**)(s32))D_00100A14)((s32)((u8 *)&((struct { u8 pad[100]; struct { u8 b[8]; } e[1]; } *)v4)->e[M(s32, v8, 0x84)]));
                (*(s32 (**)(s32))D_00100A24)(0);
                (*(s32 (**)(s32, s32, s32))D_00100630)(v8, 4, 1);
            }
            v8 = (v8 + 168);
            if (!((u32)v8 < vC)) goto done;
            goto loop;
            done:
        v10 = (v10 + 1);
    }
    (*(s32 (**)(s32, s32))D_00100588)(0, 8);
    (*(s32 (**)(s32, s32))D_00100588)(1, 6);
    v20[0] = v20[1] = v20[2] = v20[3] = 1.0f;
    (*(s32 (**)(s32))D_00100980)(((u8 *)v20));
    (*(s32 (**)(s32))D_001080E8)(0);
}
