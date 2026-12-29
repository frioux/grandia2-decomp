/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern u8 _sceGsGParam[];

u8 *sceGsGetGParam(void) {
    return _sceGsGParam;
}
