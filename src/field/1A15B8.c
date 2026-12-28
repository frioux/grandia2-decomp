#include "common.h"

extern s32 func_00192360(s32);
extern void func_001A1E50(s32);
extern void func_001A2110();
extern void func_001A23F0();
extern void func_001A2628();
extern void func_001A2810();
extern void func_001B7F60();
extern s32 ScriptFlagsGet(s32, s32);
extern s32 D_002378C4;
extern s32 D_0023A354;

void func_001A15B8(void) {
    (*((s32 (**)(s32)) 0x1003A4))(D_0023A354);
    D_002378C4 = 3;
    func_001B7F60();
    if (!((func_00192360(0x8DF) == 0) || (ScriptFlagsGet(0x1A, 7) == 2)))
        return;
    func_001A1E50(1);
    func_001A2110();
    func_001A23F0();
    if (func_00192360(0x8DF) != 0) {
        func_001A2810();
    } else {
        func_001A2628();
    }
}
