#include "common.h"
#include "field_debug.h"

extern s16 D_00236C5A; /* result of the last step */
extern u16 D_00236C5C; /* frames */
extern s32 D_00239458; /* effect */
extern char D_0023F330[];
extern void func_0018ED60(void);
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern s32 FieldBattleTransitionTick(void);
extern s32 FieldGetState(void);

/* "EncountEffect": plays the effects that lead into a battle */
void DebugEncountEffectPage(void) {
    s32 frames;

    DebugPrintf(0xA0002, STR_0023F540);
    if (FieldGetState() == 2) {
        DebugPrintf(0x30004, D_0023F330, D_00239458);
        if (D_00236C5A == 0) {
            D_00236C5A = FieldBattleTransitionTick();
            frames = D_00236C5C + 1;
            D_00236C5C = frames;
            DebugPrintf(0x30005, STR_0023F550, (s16)frames);
            if (D_00239458 >= 4) {
                func_0018ED60();
            }
            if (D_00236C5A == 1) {
                FldMoveCmdGlobalAdd12(0, 0.0f);
            }
        } else if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x40) {
                D_00239458 -= 1;
                if (D_00239458 < 0) {
                    D_00239458 = 0;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                D_00239458 += 1;
                if (D_00239458 >= 12) {
                    D_00239458 = 11;
                }
            }
            if (gFieldPad->pressed & 2) {
                D_00236C5A = 0;
                D_00236C5C = 0;
            }
        }
        DebugPuts(0x30006, STR_0023F560);
        DebugPuts(0x40007, STR_0023F568);
        DebugPuts(0x40008, STR_0023F570);
        DebugPuts(0x40009, STR_0023F578);
        switch (D_00239458) {
        case 0:
            DebugPuts(0xB0007, STR_0023F580);
            DebugPuts(0xB0008, STR_0023F598);
            DebugPuts(0xB0009, STR_0023F598);
            break;
        case 1:
            DebugPuts(0xB0007, STR_0023F5A0);
            DebugPuts(0xB0008, STR_0023F598);
            DebugPuts(0xB0009, STR_0023F598);
            break;
        case 2:
            DebugPuts(0xB0007, STR_0023F598);
            DebugPuts(0xB0008, STR_0023F5B8);
            DebugPuts(0xB0009, STR_0023F598);
            break;
        case 3:
            DebugPuts(0xB0007, STR_0023F598);
            DebugPuts(0xB0008, STR_0023F5D8);
            DebugPuts(0xB0009, STR_0023F598);
            break;
        default:
            DebugPuts(0xB0007, STR_0023F598);
            DebugPuts(0xB0008, STR_0023F598);
            DebugPuts(0xB0009, STR_0023F5F0);
            break;
        }
    }
}

typedef struct {
    f32 x, y, z;
    union { /* a union, or the stores come out in another order */
        f32 value;
        char byte;
    } w;
} Vertex;

/* a white-out style quad over the whole 640x480 screen */
void func_0018ED60(void) {
    Vertex v[4];

    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.1f;
    v[0].w.value = 0.0f;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = 0.1f;
    v[1].w.value = 0.0f;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = 0.1f;
    v[2].w.value = 0.0f;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = 0.1f;
    v[3].w.value = 0.0f;
    (*(void (**)(Vertex *, s32, s32))0x1005E4)(v, 4, 0);
}
