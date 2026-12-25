#include "common.h"

extern void FieldBattleParamsFill(s32);
extern void FieldSetState(s32);
extern s32 gBattleEncounter;

void FieldBattleStart(s32 arg0) {
    FieldSetState(3);
    FieldBattleParamsFill(arg0);
    gBattleEncounter = arg0;
}

extern char D_00244630[];
extern s32 D_0023A348;
extern s32 D_002471DC;
extern s32 D_002471E0;
extern s32 D_002471E4;
extern s32 func_00207D00(char *, s32);

static inline void ClearTo(s32 *word, s32 *end) {
    while (word < end) {
        *word++ = 0;
    }
}

/* reads a whole file to 0x108000 and clears the rest of the area */
void func_001FB120(void) {
    s32 file = func_00207D00(D_00244630, D_0023A348);

    D_002471DC = file;
    if (file != 0) {
        s32 *word;

        (*(void (**)(s32, s32 *)) 0x100354)(file, &D_002471E0);
        (*(void (**)(s32, s32 *)) 0x100350)(D_002471DC, &D_002471E4);
        (*(void (**)(s32, s32, s32)) 0x10039C)(D_002471DC, D_002471E4, 0x108000);
        ClearTo((s32 *) ((D_002471E4 << 11) + 0x108000), (s32 *) 0x178000);
    }
}

extern u8 *gBattleParams;

/* runs the battle overlay, loaded at 0x108000 */
void FieldBattleRun(void) {
    (*(void (*)(s32, u8 *)) 0x108000)(1, gBattleParams);
}
