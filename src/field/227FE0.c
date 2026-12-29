#include "common.h"

extern void *PartyGetMemberById(s32);

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} S227FE0_temp_v0;

void GuestPerchEnd(void) {
    S227FE0_temp_v0 *temp_v0;

    temp_v0 = PartyGetMemberById(9);
    temp_v0->unk8 = (u16) (temp_v0->unk8 & 0xFFBF);
}
