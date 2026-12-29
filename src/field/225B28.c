#include "common.h"

extern void FieldReadFree(s32);
extern s32 FieldReadState(s32);
extern s32 FieldReadData(s32);
extern s32 FieldReadSectors(s32);
extern s32 FieldReadStart(s32, s32, s32 *);
extern void FieldHeapFree(s32);
extern void func_00225C00(s32);
extern s32 D_0023B2B0;
extern s32 FieldHeapAlloc;
extern u32 D_00249780;

s32 func_00225B28(void) {
    s32 temp_v0;
    switch (D_0023B2B0) {
        case 0:
  do { D_00249780 = FieldReadStart(0x81, 7, &FieldHeapAlloc); D_0023B2B0 += 1; } while (0); /* matching quirk */
            return 0;
        case 1:
            if (FieldReadState(D_00249780) == 2) {
            if (FieldReadSectors(D_00249780) != 0) {
                temp_v0 = FieldReadData(D_00249780);
                func_00225C00(temp_v0);
                FieldHeapFree(temp_v0);
            }
            D_0023B2B0 = 0;
            FieldReadFree(D_00249780);
            return 1;
        }
            return 0;
        default:
            return 0;
    }
}
