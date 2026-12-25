#include "common.h"

extern s32 D_00164BBC;

void func_00121B68(s32 arg0, f32 fparg0, f32 fparg1) {
    void *temp_v1;
    if (arg0 >= 0) {
        temp_v1 = (s32 *) ((arg0 * 0x2C) + ((u8 *) (&D_00164BBC)));
        *((f32 *) (((u8 *) temp_v1) + 0)) = fparg0;
        *((f32 *) (((u8 *) temp_v1) + 4)) = fparg1;
    }
}

typedef struct {
    f32 scale;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 x, y, z;
} View121B90;

extern View121B90 D_00164B50;
extern f32 D_0016D724;
extern u8 D_00164B8C[];

/* Sets the view up for drawing, wider or not by mode. */
void func_00121B90(s32 mode) {
    f32 out[3];

    (*(void (**)(f32, f32, f32))0x1004DC)(D_00164B50.x, D_00164B50.y, D_00164B50.z);
    if (mode == 1) {
        (*(void (**)(f32, f32))0x1004E0)(D_00164B50.unk10 * D_00164B50.scale, D_00164B50.unk8);
    } else {
        (*(void (**)(f32, f32))0x1004E0)(D_00164B50.unk10 * D_00164B50.scale * D_0016D724, D_00164B50.unk8);
    }
    (*(void (**)(s32, u8 *, f32 *))0x100428)(0, D_00164B8C, out);
    (*(void (**)(f32, f32, f32))0x1004D8)(out[0], out[1], out[2]);
}

/* func_00121B90 with the second value taken part of the way to two minus itself. */
void func_00121C68(s32 mode, f32 t) {
    f32 out[3];
    f32 second;

    (*(void (**)(f32, f32, f32))0x1004DC)(D_00164B50.x, D_00164B50.y, D_00164B50.z);
    second = (2.0f - D_00164B50.unk8) * t + D_00164B50.unk8;
    if (mode == 1) {
        (*(void (**)(f32, f32))0x1004E0)(D_00164B50.unk10 * D_00164B50.scale, second);
    } else {
        (*(void (**)(f32, f32))0x1004E0)(D_00164B50.unk10 * D_00164B50.scale * D_0016D724, second);
    }
    (*(void (**)(s32, u8 *, f32 *))0x100428)(0, D_00164B8C, out);
    (*(void (**)(f32, f32, f32))0x1004D8)(out[0], out[1], out[2]);
}
