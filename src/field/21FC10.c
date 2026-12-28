#include "common.h"

extern s32 D_0023B158;
extern s32 D_00249500;
extern void *FieldHeapAlloc(s32);
extern s32 FieldReadStart(s32, s32, void *);
extern s32 FieldReadState(s32);
extern s32 FieldReadSectors(s32);
extern void *FieldReadData(s32);
extern void FieldReadFree(s32);
extern void func_0021F990(void *);

s32 func_0021FC10(void) {
    switch (D_0023B158) {
    case 0:
        D_00249500 = FieldReadStart(0x81, 8, FieldHeapAlloc);
        D_0023B158++;
        break;
    case 1:
        if (FieldReadState(D_00249500) == 2) {
            if (FieldReadSectors(D_00249500) != 0) {
                func_0021F990(FieldReadData(D_00249500));
            }
            D_0023B158 = 0;
            FieldReadFree(D_00249500);
            return 1;
        }
        break;
    }
    return 0;
}
