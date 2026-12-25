#include "common.h"

extern s32 func_001B51A8(s32);
extern void func_001F8308(void);

void func_001F8288(void) {
    **(s32 **) 0x104010 = 0;
    func_001B51A8(0);
    (*(void (**)(void)) 0x100A50)();
    (*(void (**)(void)) 0x100654)();
    (*(void (**)(void)) 0x1008B0)();
    (*(s32 (**)(void)) 0x10065C)();
    func_001F8308();
    (*(void (**)(void)) 0x101708)();
}
