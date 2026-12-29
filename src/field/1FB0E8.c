#include "common.h"
#include "slots.h"

extern void FieldBattleParamsFill(s32);
extern void FieldSetState(s32);
extern s32 gBattleEncounter;

void func_001FB0E8(s32 arg0) {
    FieldSetState(3);
    FieldBattleParamsFill(arg0);
    gBattleEncounter = arg0;
}

extern char D_00244630[];
extern s32 D_0023A348;
extern s32 D_002471DC;
extern s32 D_002471E0;
extern s32 D_002471E4;
extern s32 FieldGdFsOpen(char *, s32);

static inline void ClearTo(s32 *word, s32 *end) {
    while (word < end) {
        *word++ = 0;
    }
}

/* reads a whole file to 0x108000 and clears the rest of the area */
void FieldBattleProgramLoad(void) {
    s32 file = FieldGdFsOpen(D_00244630, D_0023A348);

    D_002471DC = file;
    if (file != 0) {
        s32 *word;

        gdFsGetFileSize(file, &D_002471E0);
        (*(void (**)(s32, s32 *)) gdFsGetFileSctSizeSlot)(D_002471DC, &D_002471E4);
        gdFsReqRd32(D_002471DC, D_002471E4, 0x108000);
        ClearTo((s32 *) ((D_002471E4 << 11) + 0x108000), (s32 *) 0x178000);
    }
}

extern u8 *gBattleParams;

/* runs the battle overlay, loaded at 0x108000 */
void FieldBattleRun(void) {
    (*(void (*)(s32, u8 *)) 0x108000)(1, gBattleParams);
}
