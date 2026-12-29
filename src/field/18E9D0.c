#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s16 gDebugEncountDone; /* result of the last step */
extern u16 gDebugEncountFrames; /* frames */
extern s32 gFieldBattleTransitionKind; /* effect */
extern char gDebugNumberFormat[];
extern void DrawScreenBlack(void);
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern s32 FieldBattleTransitionTick(void);
extern s32 FieldGetState(void);

/* "EncountEffect": plays the effects that lead into a battle */
void DebugEncountEffectPage(void) {
    s32 frames;

    njPrint(0xA0002, STR_0023F540);
    if (FieldGetState() == 2) {
        njPrint(0x30004, gDebugNumberFormat, gFieldBattleTransitionKind);
        if (gDebugEncountDone == 0) {
            gDebugEncountDone = FieldBattleTransitionTick();
            frames = gDebugEncountFrames + 1;
            gDebugEncountFrames = frames;
            njPrint(0x30005, STR_0023F550, (s16)frames);
            if (gFieldBattleTransitionKind >= 4) {
                DrawScreenBlack();
            }
            if (gDebugEncountDone == 1) {
                FldMoveCmdGlobalAdd12(0, 0.0f);
            }
        } else if (gFieldPad->held & PAD_Y) {
            if (gFieldPad->pressed & PAD_LEFT) {
                gFieldBattleTransitionKind -= 1;
                if (gFieldBattleTransitionKind < 0) {
                    gFieldBattleTransitionKind = 0;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gFieldBattleTransitionKind += 1;
                if (gFieldBattleTransitionKind >= 12) {
                    gFieldBattleTransitionKind = 11;
                }
            }
            if (gFieldPad->pressed & PAD_B) {
                gDebugEncountDone = 0;
                gDebugEncountFrames = 0;
            }
        }
        njPrintC(0x30006, STR_0023F560);
        njPrintC(0x40007, STR_0023F568);
        njPrintC(0x40008, STR_0023F570);
        njPrintC(0x40009, STR_0023F578);
        switch (gFieldBattleTransitionKind) {
        case 0:
            njPrintC(0xB0007, STR_0023F580);
            njPrintC(0xB0008, STR_0023F598);
            njPrintC(0xB0009, STR_0023F598);
            break;
        case 1:
            njPrintC(0xB0007, STR_0023F5A0);
            njPrintC(0xB0008, STR_0023F598);
            njPrintC(0xB0009, STR_0023F598);
            break;
        case 2:
            njPrintC(0xB0007, STR_0023F598);
            njPrintC(0xB0008, STR_0023F5B8);
            njPrintC(0xB0009, STR_0023F598);
            break;
        case 3:
            njPrintC(0xB0007, STR_0023F598);
            njPrintC(0xB0008, STR_0023F5D8);
            njPrintC(0xB0009, STR_0023F598);
            break;
        default:
            njPrintC(0xB0007, STR_0023F598);
            njPrintC(0xB0008, STR_0023F598);
            njPrintC(0xB0009, STR_0023F5F0);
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
void DrawScreenBlack(void) {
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
    njDrawPolygon(v, 4, 0);
}
