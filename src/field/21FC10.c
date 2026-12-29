#include "common.h"

extern s32 gFldBgReadStep;
extern s32 gFldBgRead;
extern void *FieldHeapAlloc(s32);
extern s32 FieldReadStart(s32, s32, void *);
extern s32 FieldReadState(s32);
extern s32 FieldReadSectors(s32);
extern void *FieldReadData(s32);
extern void FieldReadFree(s32);
extern void FldBgLoadData(void *);

s32 FldBgReadFile(void) {
    switch (gFldBgReadStep) {
    case 0:
        gFldBgRead = FieldReadStart(0x81, 8, FieldHeapAlloc);
        gFldBgReadStep++;
        break;
    case 1:
        if (FieldReadState(gFldBgRead) == 2) {
            if (FieldReadSectors(gFldBgRead) != 0) {
                FldBgLoadData(FieldReadData(gFldBgRead));
            }
            gFldBgReadStep = 0;
            FieldReadFree(gFldBgRead);
            return 1;
        }
        break;
    }
    return 0;
}
