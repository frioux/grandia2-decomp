// Parked: score 385.
/* volatile in delay slots */
#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    s32 unk14;
    u8 *unk18;
    u8 *unk1C;
} Draw17FA40;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Sound17FA98;
typedef struct  {
    s32 active;
    f32 alpha;
    f32 depth;
    u32 color;
    f32 target;
    f32 step;
} Fade17FAB0;
extern s32 D_0017FA08;
extern u8 D_0017FA18[];
extern volatile Draw17FA40 D_0017FA40;
extern s32 D_0017FA6C;
extern s32 D_0017FA70;
extern s32 D_0017FA74;
extern s32 D_0017FA78;
extern s32 D_0017FA7C;
extern Sound17FA98 D_0017FA98;
extern Fade17FAB0 D_0017FAB0;
extern void *D_0017FAC8;
extern s32 D_0017FC34;
extern u8 D_0017FC38[];
extern u8 D_0017FC98[];
extern void *D_0018285C;

void func_00178CC8(void);
void func_00178FA8(void);
void func_001796F8(void);
void func_001797E0(void);
void func_0017BEB0(Sound17FA98 *);
s32 func_0017C640(s32);
void func_0017D1D0(Fade17FAB0 *);

void func_00178740(void) {
    s32 voice;
    f32 scale;
    switch ((*((u32 (**)(void)) 0x10175C))()) {
        case 1:
            scale = 1.0f;
            voice = 1;
            break;
        case 0:
            scale = 0.91f;
            voice = 0x38;
            break;
        case 2:
            scale = 1.09f;
            D_0017FC34 = 1;
            voice = 0x3A;
            break;
    }
    (*((void (**)(s32, s32, s32)) 0x10043C))(voice, 0, (s32) scale);
    (*((void (**)(s32, s32)) 0x103E20))(0xF, 6);
    (*((void (**)(s32, s32, s32)) 0x100954))(0, 0, 0);
    (*((void (**)(s32, s32, s32, s32, s32)) 0x10072C))(0x27100, 0, 0x27100, 0, 0);
    (*((void (**)(s32 *, s32 *)) 0x1017B8))(&D_0017FA6C, &D_0017FA70);
    D_0017FA74 = (*((s32 (**)(s32)) 0x100420))(0);
    D_0017FA7C = (*((s32 (**)(s32)) 0x100420))(2);
    D_0017FA78 = (*((s32 (**)(s32)) 0x100420))(1);
    (*((void (**)(s32, s32, s32)) 0x100714))(0, 0, 0);
    (*((void (**)(s32)) 0x100830))(0x10);
    (*((void (**)(s32)) 0x10081C))(D_0017FA08);
    D_0017FAC8 = (*((s32 *(**)(s32)) 0x1017A8))(0x5000);
    (*((void (**)(void *, s32)) 0x100724))(D_0017FAC8, 0x5000);
    (*((void (**)(u8 *, s32)) 0x100720))(D_0017FC98, 0x80);
    (*((void (**)(void (*)(void))) 0x100A3C))(func_00178CC8);
    func_001797E0();
    D_0017FA40.unk14 = 0;
    D_0017FA40.unk18 = D_0017FC38;
    D_0017FA40.unkC = 1.0f;
    D_0017FA40.unk10 = 1.0f;
    D_0017FA40.unk1C = D_0017FA18;
    D_0018285C = (*((s32 *(**)(s32)) 0x1017A8))(0x4000);
    D_0017FA98.unkC = -1;
    D_0017FA98.unk0 = -1;
    D_0017FA98.unk10 = -1;
    D_0017FA98.unk4 = -1;
    func_0017BEB0(&D_0017FA98);
    D_0017FA98.unk0 = func_0017C640(0x6C1);
    func_00178FA8();
    func_001796F8();
    D_0017FAB0.active = 1;
    D_0017FAB0.alpha = 1.0f;
    D_0017FAB0.depth = -1.0f;
    D_0017FAB0.step = -0.15f;
    D_0017FAB0.color = 0;
    D_0017FAB0.target = 0.0f;
    func_0017D1D0(&D_0017FAB0);
    (*((void (**)(void)) 0x100660))();
}
