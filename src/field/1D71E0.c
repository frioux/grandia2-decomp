#include "common.h"

extern void ChrTenantSlotsMoveAdd42(void *, s32, s32, f32, f32);
extern void ChrTenantSlotsMoveCancel(void *);
extern s32 ChrTenantSoundPlayAt(s16, s32);

void ChrTenantAiSetMode(void *arg0, s32 arg1) {
    u16 temp_s1;
    temp_s1 = arg1 & 0xFFFF;
    if (!(((temp_s1 != 2) || ((*((u16 *) (((u8 *) arg0) + 4))) != temp_s1)) && (!((*((u16 *) (((u8 *) arg0) + 8))) & 0x40))))
        return;
    if (((temp_s1 == 3) && ((*((u16 *) (((u8 *) arg0) + 4))) == 2)) && ((*((void **) (((u8 *) arg0) + 0x4C))) != 0)) {
        ChrTenantSlotsMoveCancel(arg0);
        ChrTenantSlotsMoveAdd42(arg0, 0, 0, 0.0f, 0.0f);
    }
    *((u16 *) (((u8 *) arg0) + 4)) = temp_s1;
    *((s8 *) (((u8 *) arg0) + 0x46)) = 0;
    *((s8 *) (((u8 *) arg0) + 0x45)) = 0;
    *((s16 *) (((u8 *) arg0) + 0x48)) = 0;
    if ((temp_s1 == 2) && ((*((void **) (((u8 *) arg0) + 0x4C))) != 0)) {
        ChrTenantSlotsMoveAdd42(arg0, 0x110000, -1, 0.0f, 0.1f);
        ChrTenantSoundPlayAt(*((s16 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x4C)))) + 0x10)), (*((s32 *) (((u8 *) arg0) + 0xC))) + 8);
    }
}
