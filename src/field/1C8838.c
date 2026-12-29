#include "common.h"

extern u8 *mapModelTable;

s32 ItemCanMemberUse(s32 arg0, s32 arg1) {
    s32 temp_v1;
    s32 *temp_new;
    temp_new = (s32 *) (((u8 *) (mapModelTable + (arg1 * 0x50))) + 0x44);
    temp_v1 = *temp_new;
    if (temp_v1 == 0xFFFFFFFF) {
        return 0;
    }
    return (((s32) (*(mapModelTable + temp_v1))) >> arg0) & 1;
}
