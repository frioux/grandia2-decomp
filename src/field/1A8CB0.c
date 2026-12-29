#include "common.h"
#include "slots.h"
#include "field_save.h"
#include "save_file.h"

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
