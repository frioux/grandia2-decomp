#include "common.h"
#include "field_read.h"
#include "field_heap.h"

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

extern s32 D_0023944C; /* the load's step */
extern s32 D_0023A238;
extern s32 D_002471D8;

/* returns the slot's id, a u8 */
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 id);
extern s32 FieldReadSectors(s32 id);
extern void *FieldReadData(s32 id);
extern s32 FieldReadFree(s32 id);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);

void FieldBattleLoadTick(void) {
    s32 step = D_0023944C;
    s32 to; /* matching quirk: the address as a variable, below */

    if (step == 0) {
        s32 state = (*(s32 (**)(s32))0x10035C)(D_002471DC);

        if (state == 1) {
            D_0023944C = state;
            (*(void (**)(s32))0x100308)(D_002471DC);
        } else {
            to = 0x108000;
            if (state != 2) {
                (*(void (**)(s32, s32, s32))0x10039C)(D_002471DC, D_002471E4, to);
            }
        }
    } else if (step == 1) {
        s32 file = *(s32 *)(gBattleParams + 0x1DC);

        D_002471D8 = FieldReadStart(7, file ? file : step, FieldHeapAlloc);
        D_0023944C++;
    } else if (step == 2) {
        if (FieldReadState(D_002471D8) == 2) {
            s32 sectors = FieldReadSectors(D_002471D8);
            void *data = FieldReadData(D_002471D8);

            (*(void (**)(s32, void *, u32))0x1007C0)(D_0023A238, data, (u32)(sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(D_002471D8);
            D_0023944C++;
        }
    }
}
