#include "common.h"
#include "field_read.h"
#include "field_heap.h"
#include "slots.h"

extern void FieldBattleParamsFill(s32);
extern void FieldSetState(s32);
extern s32 gBattleEncounter;

void FieldBattleStart(s32 arg0) {
    FieldSetState(3);
    FieldBattleParamsFill(arg0);
    gBattleEncounter = arg0;
}

extern char gBattleProgramFileName[];
extern s32 gFieldProgramDir;
extern s32 gBattleProgramFile;
extern s32 gBattleProgramSize;
extern s32 gBattleProgramSectors;
extern s32 FieldGdFsOpen(char *, s32);

static inline void ClearTo(s32 *word, s32 *end) {
    while (word < end) {
        *word++ = 0;
    }
}

/* reads a whole file to 0x108000 and clears the rest of the area */
void FieldBattleProgramLoad(void) {
    s32 file = FieldGdFsOpen(gBattleProgramFileName, gFieldProgramDir);

    gBattleProgramFile = file;
    if (file != 0) {
        s32 *word;

        gdFsGetFileSize(file, &gBattleProgramSize);
        (*(void (**)(s32, s32 *)) gdFsGetFileSctSizeSlot)(gBattleProgramFile, &gBattleProgramSectors);
        gdFsReqRd32(gBattleProgramFile, gBattleProgramSectors, 0x108000);
        ClearTo((s32 *) ((gBattleProgramSectors << 11) + 0x108000), (s32 *) 0x178000);
    }
}

extern u8 *gBattleParams;

/* runs the battle overlay, loaded at 0x108000 */
void FieldBattleRun(void) {
    (*(void (*)(s32, u8 *)) 0x108000)(1, gBattleParams);
}

extern s32 gBattleLoadStep; /* the load's step */
extern s32 gBattleDataBuffer;
extern s32 gBattleDataRead;

/* returns the slot's id, a u8 */
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 id);
extern s32 FieldReadSectors(s32 id);
extern void *FieldReadData(s32 id);
extern s32 FieldReadFree(s32 id);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);

void FieldBattleLoadTick(void) {
    s32 step = gBattleLoadStep;
    s32 to; /* matching quirk: the address as a variable, below */

    if (step == 0) {
        s32 state = gdFsGetStat(gBattleProgramFile);

        if (state == 1) {
            gBattleLoadStep = state;
            gdFsClose(gBattleProgramFile);
        } else {
            to = 0x108000;
            if (state != 2) {
                gdFsReqRd32(gBattleProgramFile, gBattleProgramSectors, to);
            }
        }
    } else if (step == 1) {
        s32 file = *(s32 *)(gBattleParams + 0x1DC);

        gBattleDataRead = FieldReadStart(7, file ? file : step, FieldHeapAlloc);
        gBattleLoadStep++;
    } else if (step == 2) {
        if (FieldReadState(gBattleDataRead) == 2) {
            s32 sectors = FieldReadSectors(gBattleDataRead);
            void *data = FieldReadData(gBattleDataRead);

            (*(void (**)(s32, void *, u32))njMemCopySQSlot)(gBattleDataBuffer, data, (u32)(sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(gBattleDataRead);
            gBattleLoadStep++;
        }
    }
}
