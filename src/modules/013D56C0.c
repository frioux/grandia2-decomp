#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100428[];
extern u8 D_001004D8[];
extern u8 D_001004DC[];
extern u8 D_001004E0[];
extern u8 D_00108370[];

void func_013D56C0(s32 a0, f32 a1) {
    s32 v8;
    f32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    s32 pad40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    s32 pad50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    s32 pad60;
    s32 pad64;
    s32 pad68;
    s32 pad6C;
    s32 pad70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    s32 pad80;
    s32 pad84;
    s32 pad88;
    s32 pad8C;
    s32 pad90;
    s32 pad94;
    s32 pad98;
    s32 pad9C;
    s32 padA0;
    s32 padA4;
    s32 padA8;
    s32 padAC;
    s32 padB0;
    s32 padB4;
    s32 padB8;
    s32 padBC;
    s32 padC0;
    s32 padC4;
    s32 padC8;
    s32 padCC;
    s32 padD0;
    s32 padD4;
    s32 padD8;
    s32 padDC;
    s32 padE0;
    s32 padE4;
    s32 padE8;
    s32 padEC;
    s32 padF0;
    s32 padF4;
    s32 padF8;
    s32 padFC;
    f32 v100;
    f32 v104;
    f32 v108;
    v8 = *(s32 *)D_00108370;
    if (0.0f < a1) {
        vC = (a1 * (*(f32 *)a0 - M(f32, v8, 0x14)));
        v10 = (a1 * (M(f32, a0, 0x4) - M(f32, v8, 0x18)));
        v14 = (a1 * (M(f32, a0, 0x8) - M(f32, v8, 0x1c)));
        v18 = (a1 * (M(f32, a0, 0xc) - (M(f32, v8, 0x10) * *(f32 *)v8)));
        v1C = (a1 * (M(f32, a0, 0x10) - M(f32, v8, 0x8)));
    } else {
        vC = 0.0f;
        v10 = 0.0f;
        v14 = 0.0f;
        v18 = 0.0f;
        v1C = 0.0f;
    }
    (*(s32 (**)(f32, f32, f32))D_001004DC)((M(f32, v8, 0x14) + vC), (M(f32, v8, 0x18) + v10), (M(f32, v8, 0x1c) + v14));
    (*(s32 (**)(f32, f32))D_001004E0)(((M(f32, v8, 0x10) * *(f32 *)v8) + v18), (M(f32, v8, 0x8) + v1C));
    (*(s32 (**)(s32, s32, s32))D_00100428)(0, ((*(s32 *)D_00108370) + 60), ((u8 *)&v100));
    (*(s32 (**)(f32, f32, f32))D_001004D8)(v100, v104, v108);
}
