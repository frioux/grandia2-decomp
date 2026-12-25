#include "common.h"
#include "field_draw.h"

typedef struct {
    NJS_TEXANIM anim[12];
} MenuAnims;

typedef struct {
    s32 unk0[14];
} Unused;

typedef struct {
    u8 unk0[0x98];
    s32 current;
} MenuState;

#define njSetTextureColor (*(void (**)(u32, s32))0x1009E0)

extern MenuAnims D_00240948;
extern Unused D_00240A38;
extern NJS_TEXLIST D_002397D0;
extern MovingWindow *D_0023848C;
extern MenuState D_002372C0;
extern s32 D_00246818; /* the screen drawn last */
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBCC8(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBD20(s32 n, f32 x, f32 y);

/* the title and the eight choices of one of the menu's screens */
void func_001B45F0(s32 chosen) {
    NJS_SPRITE sprite;
    Unused unused = D_00240A38;
    MenuAnims anims = D_00240948;
    s32 current = D_002372C0.current;
    MovingWindow *window = D_0023848C;
    s32 i;
    s32 j;

    njSetTextureColor(0x89000002, 0);
    sprite.tlist = &D_002397D0;
    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (chosen != 0 || D_00246818 != 0) {
        func_001BBD20(6, 32.0f, 40.0f);
        func_001BBC70(anims.anim, 1, 70.0f, 44.0f);
    }
    if (window[1].window.unk0 == 1 || window[1].frames != 0) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 4; i++) {
                if (current == j * 4 + i && (chosen == 0x11 || chosen == 0x20)) {
                    njSetTextureColor(0x89000002, 0);
                } else {
                    njSetTextureColor(0x89000002, 0x20);
                }
                func_001BBCC8(anims.anim, j * 4 + i + 2, window[1].window.x + j * 144, window[1].window.y + i * 32);
            }
        }
        njSetTextureColor(0x89000002, 0);
    }
    D_00246818 = chosen;
}
