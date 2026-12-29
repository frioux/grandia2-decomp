#include "common.h"
#include "slots.h"

extern s32 MenuCardBeepSet(s32);
extern void FieldSystemShutdown(void);

void FieldSoftReset(void) {
    **(s32 **) 0x104010 = 0;
    MenuCardBeepSet(0);
    njStopDisplay();
    func_00258FB8();
    njReleaseTextureAll();
    (*(s32 (**)(void)) IpPanelUpdateSlot)();
    FieldSystemShutdown();
    syBtExit();
}
