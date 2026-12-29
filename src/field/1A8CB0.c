#include "common.h"
#include "slots.h"
#include "field_save.h"

typedef struct {
    u8 pad0[0x78];
    s32 screenX, screenY;
} ArgData;

extern ArgData *gFieldArgData;
extern s32 gFieldProgramArg;

s32 FieldGetState(void);


/* moves the picture by the offset set on the options page */
void MenuApplyScreenOffset(void) {
    if (FieldGetState() != 0) {
        njAdjustDisplay(gSaveData->screenX, gSaveData->screenY);
    } else if (gFieldProgramArg & 1) {
        njAdjustDisplay(gFieldArgData->screenX, gFieldArgData->screenY);
    } else {
        njAdjustDisplay(0, 0);
    }
}
