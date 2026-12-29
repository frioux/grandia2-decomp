#include "common.h"
#include "slots.h"

extern void EvtScnrInputUpdate(s32);
extern void func_00204B58();

void func_00204C08(s32 arg0) {
    func_00204B58();
    EvtScnrInputUpdate(arg0);
}

typedef struct  {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x44];
    s32 unk4C;
} S204C30Info;
typedef struct  {
    u8 pad0[2];
    u16 unk2;
    u8 pad4[0x48];
    s32 unk4C;
    u8 pad50[0xC];
} S204C30Slot;
extern s32 D_00237298;
extern S204C30Slot *D_002395B4;
extern s32 D_002395C4;
extern s32 D_0024738C;
extern S204C30Info *func_00204360();
extern void EvtScnrFlagSet(s32, s32);
extern void SaveFileName(u8, char *);

void McUpdate(s32 slot, s32 file) {
    char name[0x20];
    S204C30Info *info;
    D_0024738C++;
    info = func_00204360(slot);
    EvtScnrFlagSet(0x8D0, 0);
    switch (D_002395C4) {
        case 2:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 3:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 4:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 5:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 6:
            break;
        case 7:
            EvtScnrFlagSet(0x8D0, 1);
            break;
    }
    switch (D_002395C4) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            *(*((volatile s32 **) 0x104010)) = 3;
            do {
            if (func_002544E8(slot) == 0) {
                if (info->unk4 == 0) {
                    *(*((s32 **) 0x104010)) = 2;
                } else {
                    *(*((s32 **) 0x104010)) = 1;
                }
                D_0024738C = 0;
            }
        }
        while (0); /* matching quirk */
            break;
        case 1:
        case 6:
            if ((*(*((s32 **) 0x104010))) != 0) {
            if ((D_002395B4[slot].unk4C != 1) || (D_002395B4[slot].unk2 != 1)) {
                *(*((s32 **) 0x104010)) = 0;
            }
        }
            break;
    }
    if (((*(*((s32 **) 0x104010))) == 1) || ((*(*((s32 **) 0x104010))) == 2)) {
        if (D_0024738C >= 15) {
            if (slot) {
                *(*((s32 **) 0x104010)) = 0;
            } else {
                *(*((s32 **) 0x104010)) = 0;
            }
        }
    }
    switch (D_002395C4) {
        case 0:
            do {
            if (info->unk4C != 0) {
                D_002395C4 = 1;
            }
        }
        while (0); /* matching quirk */
            break;
        case 1:
            SaveFileName(file, name);
            if (info->unk4C == 0) {
            D_002395C4 = 0;
        }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (func_002544E8(slot) == 0) {
            D_002395C4 = 6;
        }
            break;
        case 6:
            if (D_00237298 == 1) {
            D_00237298 = 2;
        }
            break;
    }
}
