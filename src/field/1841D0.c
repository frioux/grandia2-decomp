#include "common.h"
#include "field_debug.h"

extern s32 gDebugScenarioCursor;
extern s32 gDebugScenarioPage;
extern s32 D_00236B38;
extern char D_0023DB30[]; /* the cursor mark */

void DebugScenarioSelect(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugScenarioCursor -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugScenarioCursor += 1;
        }
        if (gDebugScenarioCursor >= 5) {
            gDebugScenarioCursor = 0;
        }
        if (gDebugScenarioCursor < 0) {
            gDebugScenarioCursor = 4;
        }
        if (gFieldPad->pressed & 0x10000) {
            D_00236B38 = 0;
            gDebugScenarioPage = gDebugScenarioCursor + 1;
        }
    }
    DebugPuts((gDebugScenarioCursor + 5) | 0x20000, D_0023DB30);
    DebugPuts(0x30005, STR_0023DB38);
    DebugPuts(0x30006, STR_0023DB48);
    DebugPuts(0x30007, STR_0023DB58);
    DebugPuts(0x30008, STR_0023DB68);
    DebugPuts(0x30009, STR_0023DB80);
}
