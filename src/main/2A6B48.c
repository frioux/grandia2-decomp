/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern u8 _sceSifCmdData[];

u8 *sceSifGetDataTable(void) {
    return _sceSifCmdData;
}
