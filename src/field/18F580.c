#include "common.h"
#include "field_debug.h"

typedef struct {
    f32 value[16];
} RainSetup;

typedef struct {
    s32 value[6];
} RainCounts;

typedef struct {
    f32 x, y;
    u8 pad8[0x18];
} RainState;

extern s16 D_00236C84; /* cursor row */
extern char D_0023F360[];
extern char D_0023F368[];
extern char D_0023F390[]; /* the cursor mark */
extern s32 func_00207568(void);
extern void func_002226B0(RainSetup *);
extern void func_00223798(void);
extern void func_00223A40(RainSetup *, RainState *);
extern void func_00223B30(RainSetup *, s32);
extern void func_00223C70(RainCounts *);
extern void func_00223CC0(RainCounts *, s32);

/* the rain editor */
void func_0018F580(void) {
    RainSetup setup;
    RainState state;
    RainCounts counts;

    DebugPrintf(0xA0002, STR_0023F6F0);
    if (func_00207568() == 2) {
        func_00223A40(&setup, &state);
        func_00223C70(&counts);
        if (setup.value[0] <= 0.0f) {
            DebugPrintf(0x30005, D_0023F360);
        } else {
            DebugPrintf(0x30005, D_0023F368);
        }
        DebugPrintf(0x30006, STR_0023F700, (s32)setup.value[0]);
        DebugPrintf(0x30007, STR_0023F710, setup.value[1]);
        DebugPrintf(0x30008, STR_0023F728, setup.value[2]);
        DebugPrintf(0x30009, STR_0023F740, setup.value[3]);
        DebugPrintf(0x3000A, STR_0023F758, setup.value[4]);
        DebugPrintf(0x3000B, STR_0023F770, setup.value[5]);
        DebugPrintf(0x3000C, STR_0023F788, setup.value[6]);
        DebugPrintf(0x3000D, STR_0023F7A0, setup.value[7]);
        DebugPrintf(0x3000E, STR_0023F7B8, setup.value[8]);
        DebugPrintf(0x3000F, STR_0023F7D0, setup.value[9]);
        DebugPrintf(0x30010, STR_0023F7E8, setup.value[10]);
        DebugPrintf(0x30011, STR_0023F800, (s32)setup.value[11]);
        DebugPrintf(0x30012, STR_0023F810, (s32)setup.value[12]);
        DebugPrintf(0x30013, STR_0023F820, (s32)setup.value[13]);
        DebugPrintf(0x30014, STR_0023F830, (s32)setup.value[14]);
        DebugPrintf(0x30015, STR_0023F840, counts.value[0]);
        DebugPrintf(0x30016, STR_0023F850, counts.value[1]);
        DebugPrintf(0x30017, STR_0023F860, counts.value[2]);
        DebugPrintf(0x30018, STR_0023F870, counts.value[3]);
        DebugPrintf(0x30019, STR_0023F880, counts.value[4]);
        DebugPrintf(0x3001A, STR_0023F890, counts.value[5]);
        DebugPuts(D_00236C84 | 0x20000, D_0023F390);
        DebugPrintf(0x180011, STR_0023F8A0, (s32)state.x);
        DebugPrintf(0x180012, STR_0023F8B0, (s32)state.y);
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x10) {
                D_00236C84 -= 1;
                if (D_00236C84 < 5) {
                    D_00236C84 = 26;
                }
            } else if (gFieldPad->pressed & 0x20) {
                D_00236C84 += 1;
                if (D_00236C84 >= 27) {
                    D_00236C84 = 5;
                }
            }
            if (D_00236C84 >= 7 && D_00236C84 <= 20) {
                s32 i = D_00236C84 - 6;

                if (gFieldPad->pressed & 0x40) {
                    setup.value[i] -= 1.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    setup.value[i] += 1.0f;
                }
                func_00223B30(&setup, 0xFFFF);
            }
            if (D_00236C84 >= 21 && D_00236C84 <= 26) {
                s32 i = D_00236C84 - 21;

                if (gFieldPad->pressed & 0x40) {
                    counts.value[i] -= 1;
                }
                if (gFieldPad->pressed & 0x80) {
                    counts.value[i] += 1;
                }
                func_00223CC0(&counts, 0xFFFF);
            }
            if (D_00236C84 == 5 && (gFieldPad->pressed & 0x82)) {
                if (setup.value[0] <= 0.0f) {
                    setup.value[9] = setup.value[13];
                    func_002226B0(&setup);
                } else {
                    func_00223798();
                }
                D_00236C84 = 5;
            }
        }
    }
}
