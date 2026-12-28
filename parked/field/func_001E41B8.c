/* score 225 */
#include "common.h"

#include "field_occ.h"

s32 OccIsActive(s16 i) {
    if (i < D_00238F68->count) {
        if (D_00238F68->items[i].flags & 0x10) {
            return 1;
        }
    }
    return 0;
}
