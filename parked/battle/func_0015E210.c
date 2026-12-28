/* Parked: score 430 (levers). */
#include "common.h"
#include "battle.h"

typedef struct {
    u8 unk0[0x24];
    void (*draw)(void);
} Effect;

typedef struct {
    u8 unk0[8];
    s32 flags;
    f32 unkC;
    u8 unk10[0x74];
    f32 unk84;
    u8 unk88[0x1CC];
} Actor;

extern Effect D_00170910;
extern s32 D_00170938[12];
extern Actor D_00161B18_[12] asm("D_00161B18");
extern void func_0015ED00(s32 i, Actor *actor);
extern void DrawViewSet(s32 a);

void func_0015E210(void) {
    f32 colour[4];
    Effect *effect = &D_00170910;
    s32 i;
    do {
    }
    while (0);
    if (effect->draw != 0) {
        effect->draw();
    }
    (*((s32 (**)(void)) 0x10066C))();
    for (i = 0; i < 12; i++) {
        if (D_00170938[i] != 0) {
            do {
            }
            while (0);
            if ((!(D_00161B18_[i].flags & 1)) || ((D_00161B18_[i].unkC > 0.0f) && (D_00161B18_[i].unk84 <= 0.0f))) {
                func_0015ED00(D_00170938[i], &D_00161B18_[i]);
            }
        }
    }
    colour[3] = 1.0f;
    colour[2] = 1.0f;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    (*((s32 (**)(f32 *)) 0x100980))(colour);
    (*((s32 (**)(s32, s32)) 0x100588))(0, 8);
    (*((s32 (**)(s32, s32)) 0x100588))(1, 6);
    DrawViewSet(0);
    (*((s32 (**)(void)) 0x100670))();
}
