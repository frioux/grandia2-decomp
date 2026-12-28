#include "common.h"
#include "slots.h"

extern s32 func_001B51A8(s32);
extern void func_001F8308(void);

void func_001F8288(void) {
    **(s32 **) 0x104010 = 0;
    func_001B51A8(0);
    njStopDisplay();
    func_00258FB8();
    njReleaseTextureAll();
    (*(s32 (**)(void)) IpPanelUpdateSlot)();
    func_001F8308();
    func_0025EE20();
}
