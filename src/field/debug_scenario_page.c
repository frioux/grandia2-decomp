/*
 * The debug scenario page.
 */
#include "common.h"
#include "slots.h"

extern s32 gDebugScenarioPage;

extern void DebugScenarioSelect(void);
extern void DebugMessageTestPage(void);
extern void MsgClose(void);
extern void DebugMessageStatePage(void);
extern void DebugFlagsTestPage(s32);

s32 DebugScenarioPage(void) {
    (*(s32 (**)(s32, char *))njPrintSlot)(0x20002, STR_0023DB00);
    switch (gDebugScenarioPage) {
    case 0:
        DebugScenarioSelect();
        break;
    case 1:
        DebugMessageTestPage();
        break;
    case 2:
        MsgClose();
        gDebugScenarioPage = 0;
        break;
    case 3:
        DebugMessageStatePage();
        break;
    case 4:
        DebugFlagsTestPage(0);
        break;
    case 5:
        DebugFlagsTestPage(1);
        break;
    case 6:
        DebugFlagsTestPage(2);
        break;
    case 7:
        DebugFlagsTestPage(3);
        break;
    }
    return gDebugScenarioPage + 1;
}
