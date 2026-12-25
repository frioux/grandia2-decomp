#include "common.h"

typedef struct {
    s32 mode;
    u8 pad4[0x18];
    f32 unk1C;
    f32 unk20;
} Unk165C88;

typedef struct {
    s32 unk0;
    u8 pad4[0x38];
    s32 unk3C;
    f32 unk40;
    s32 unk44;
    s32 unk48;
} Unk1656E8;

extern Unk165C88 D_00165C88;
extern Unk1656E8 D_001656E8;
extern s32 D_00165738[];
extern f32 func_00125A78(void);
extern void func_00125B20(s32, s32, s32, s32);

void func_001259E8(void) {
    (*(void (**)(s32 *))0x10070C)(D_00165738);
    D_00165738[7] = 0x2000;
    D_001656E8.unk0 = 0;
    D_001656E8.unk3C = 0x2000;
    D_001656E8.unk40 = func_00125A78();
    func_00125B20(1, 0, 0, 0);
    D_001656E8.unk44 = 0;
    D_001656E8.unk48 = 0;
    D_00165C88.mode = 0;
    D_00165C88.unk1C = D_00165C88.unk20 = 0.0f;
}
