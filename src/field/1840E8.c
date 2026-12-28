#include "common.h"
#include "slots.h"

extern s32 gDebugScenarioPage;
extern void DebugScenarioSelect(void);
extern void func_00184320(void);
extern void MsgClose(void);
extern void func_00184998(void);
extern void func_00184C40(s32);

s32 DebugScenarioPage(void) {
    (*(s32 (**)(s32, char *))njPrintSlot)(0x20002, STR_0023DB00);
    switch (gDebugScenarioPage) {
    case 0:
        DebugScenarioSelect();
        break;
    case 1:
        func_00184320();
        break;
    case 2:
        MsgClose();
        gDebugScenarioPage = 0;
        break;
    case 3:
        func_00184998();
        break;
    case 4:
        func_00184C40(0);
        break;
    case 5:
        func_00184C40(1);
        break;
    case 6:
        func_00184C40(2);
        break;
    case 7:
        func_00184C40(3);
        break;
    }
    return gDebugScenarioPage + 1;
}
