#include "common.h"
#include "slots.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 pad4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 name[0x38];
    s32 pad4C;
    s32 unk50;
    u8 pad54[8];
} Slot5C;

extern Slot5C *D_002395B4;

void func_002045D0(s32 index) {
    Slot5C *slot = &D_002395B4[index];

//P
    slot->unk8 = 0;
    slot->unkC = 0;
    slot->unk10 = 0;
    slot->unk0 = 0;
    slot->unk2 = 0;
    slot->unk50 = 0;
//E
//{
    (*(void (**)(u8 *, s32, s32)) memsetSlot)(slot->name, 0, 0x38);
//|
    (*(s32 (**)(u8 *, s32, s32)) memsetSlot)(slot->name, 0, 0x38);
//}
}
