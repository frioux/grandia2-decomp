#include "common.h"

extern void FieldReadFree(s32);
extern s32 FieldReadState(s32);
extern s32 FieldReadData(s32);
extern s32 FieldReadSectors(s32);
extern u8 FieldReadStart(s32, s32, s32 *);
extern void FieldHeapFree(s32);
extern void FldSkyFileLoad(s32);
extern s32 gFldSkyLoadPhase;
extern s32 FieldHeapAlloc;
extern u32 gFldSkyRead;

s32 FldSkyLoadStep(void) {
    s32 temp_v0;
    switch (gFldSkyLoadPhase) {
        case 0:
  do { gFldSkyRead = FieldReadStart(0x81, 7, &FieldHeapAlloc); gFldSkyLoadPhase += 1; } while (0); /* matching quirk */
            return 0;
        case 1:
            if (FieldReadState(gFldSkyRead) == 2) {
            if (FieldReadSectors(gFldSkyRead) != 0) {
                temp_v0 = FieldReadData(gFldSkyRead);
                FldSkyFileLoad(temp_v0);
                FieldHeapFree(temp_v0);
            }
            gFldSkyLoadPhase = 0;
            FieldReadFree(gFldSkyRead);
            return 1;
        }
            return 0;
        default:
            return 0;
    }
}
