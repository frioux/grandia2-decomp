#include "common.h"

typedef struct {
    u8 pad0[0x70];
    f32 radius;
    u8 pad74[0xC];
    f32 x;
    f32 y;
    f32 z;
} Unk129058;

/* The disc keeps this constant at 0x167B90. */

void BtlUnitMoveClamped(Unk129058 *p, f32 dx, f32 dz) {
    f32 x = p->x + dx;
    f32 z = p->z + dz;
    f32 over;
    s32 angle;

    p->x = x;
    p->z = z;
    over = (*(f32 (**)(f32))0x100A4C)(x * x + z * z) + p->radius - 900.0f;
    if (over > 0.0f) {
        angle = (s32)((*(f32 (**)(f32, f32))0x10190C)(p->x, p->z) * 65536.0 / 6.283184);
        p->x -= (*(f32 (**)(s32))0x100A44)(angle) * over;
        p->z -= (*(f32 (**)(s32))0x100598)(angle) * over;
    }
}

extern u32 D_0016184C;
extern volatile u32 D_00108040;
extern s32 D_00164B2C;
extern char D_00167B98[], D_00167BA8[], D_00167BB0[], D_00167BB8[];
extern void func_0010E350(s32, s32);

void func_00129168(void) {
    if (D_0016184C & 0xC0) {
        D_00108040 ^= 0x80000;
    }
    (*((void (**)(s32, char *)) 0x100810))(0x10007, D_00167B98);
    func_0010E350(2, D_00164B2C + 9);
    (*((void (**)(s32, char *)) 0x100810))(0x40009, D_00167BA8);
    (*((s32 (**)(s32, char *)) 0x100810))(0x90009, (D_00108040 & 0x80000) ? (D_00167BB0) : (D_00167BB8));
}
