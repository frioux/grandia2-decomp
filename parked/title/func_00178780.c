// Parked: score 705. Fewer table addresses are kept in saved registers than on the disc.
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Slots178780;
typedef struct  {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} View178780;
extern s32 D_00187A84;
extern u8 D_00187A90[];
extern s32 D_00187A94;
extern NJS_SPRITE D_00187A98;
extern s32 D_00187AC4;
extern s32 D_00187AC8;
extern s32 D_00187ACC;
extern s32 D_00187AD0;
extern s32 D_00187AD4;
extern Slots178780 D_00187AF0;
extern View178780 D_00187B08;
extern void *D_00187B20;
extern u8 D_00187C60[];
extern s32 D_00187C70[4][3];
extern u8 D_00187CC0[];
extern s32 *D_0018BA78;
extern void *D_0018BA7C;
extern NJS_TEXANIM D_0018C180;
extern void func_00178E30(void);
extern void func_00179748(void);
extern void func_00179BB0();
extern void func_00179F00();
extern void func_0017A768();
extern void func_0017DE50();
extern void func_0017E368();
extern void func_00183A00();
extern s32 func_00184190();
extern void func_00185548(void);

void func_00178780(void) {
    s32 *flags;
    s32 mode;
    f32 scale;
    s32 i;
    s32 j;
    switch ((*((s32 (**)(void)) 0x10175C))()) {
        case 1:
            scale = 1.0f;
            mode = 1;
            break;
        case 0:
            mode = 0x38;
            scale = 0.91f;
            break;
        case 2:
            mode = 0x3A;
            scale = 1.09f;
            break;
    }
    (*((void (**)(s32, s32, s32)) 0x10043C))(mode, 0, scale);
    (*((void (**)(s32, s32)) 0x103E20))(0xF, 6);
    (*((void (**)(s32, s32)) 0x100408))(0, 0);
    (*((void (**)(s32, s32, s32)) 0x100954))(0, 0, 0);
    (*((void (**)(s32, s32, s32, s32, s32)) 0x10072C))(0x27100, 0, 0x27100, 0, 0);
    (*((void (**)(s32 *, s32 *)) 0x1017B8))(&D_00187AC4, &D_00187AC8);
    D_00187ACC = (*((s32 (**)(s32)) 0x100420))(0);
    D_00187AD4 = (*((s32 (**)(s32)) 0x100420))(2);
    D_00187AD0 = (*((s32 (**)(s32)) 0x100420))(1);
    (*((void (**)(s32, s32, s32)) 0x100714))(0, 0, 0);
    (*((void (**)(s32)) 0x100830))(0x10);
    (*((void (**)(s32)) 0x10081C))(D_00187A84);
    D_00187B20 = (*((s32 *(**)(s32)) 0x1017A8))(0x5000);
    (*((void (**)(void *, s32)) 0x100724))(D_00187B20, 0x5000);
    (*((void (**)(u8 *, s32)) 0x100720))(D_00187CC0, 0x80);
    (*((void (**)(s32)) 0x10081C))(D_00187A84);
    (*((void (**)(void (*)(void))) 0x100A3C))(func_00178E30);
    flags = *((s32 **) 0x10400C);
    *flags &= ~1;
    func_00179BB0();
    func_00185548();
    func_0017E368();
    D_00187A98.tlist = (NJS_TEXLIST *) D_00187C60;
    D_00187A98.tanim = &D_0018C180;
    D_00187A98.sx = 1.0f;
    D_00187A98.ang = 0;
    D_00187A98.sy = 1.0f;
    func_00179F00();
    D_0018BA7C = (*((s32 *(**)(s32)) 0x1017A8))(0x10000);
    (*((void (**)(void *, s32, s32)) 0x10199C))(D_0018BA7C, 0, 0x10000);
    func_0017A768();
    D_00187AF0.unk4 = -1;
    D_00187AF0.unkC = -1;
    D_00187AF0.unk0 = -1;
    do {
        D_00187AF0.unk10 = -1;
    }
    while (0);
    func_00183A00();
    D_00187AF0.unk0 = func_00184190(0x6BC);
    func_00179748();
    D_00187A94 = (*D_0018BA78) & 0x7F;
    ((s32 (*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(D_0018BA78, 0, 0xE84);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            D_00187C70[i][j] = 0;
        }
    }
    D_00187B08.unk0 = 1;
    D_00187B08.unk14 = -0.06f;
    D_00187B08.unk8 = 1.25f;
    D_00187B08.unk4 = 1.0f;
    D_00187B08.unkC = 0;
    D_00187B08.unk10 = 0;
    func_0017DE50(0xFF, D_00187A90);
    (*((void (**)(void)) 0x100660))();
}
