#include "common.h"
#include "slots.h"

extern void McUnmount(s32);
extern void func_00204B58();

void SaveCardClose(s32 arg0) {
    func_00204B58();
    McUnmount(arg0);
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
extern s32 gMenuCardStep;
extern S204C30Slot *gMcWork;
extern s32 gMcOperation;
extern s32 gMcUpdateFrames;
extern S204C30Info *McGetWork();
extern void EvtScnrFlagSet(s32, s32);
extern void SaveFileName(u8, char *);

void McUpdate(s32 slot, s32 file) {
    char name[0x20];
    S204C30Info *info;
    gMcUpdateFrames++;
    info = McGetWork(slot);
    EvtScnrFlagSet(0x8D0, 0);
    switch (gMcOperation) {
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
    switch (gMcOperation) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            *(*((volatile s32 **) 0x104010)) = 3;
            do {
            if (mcStat(slot) == 0) {
                if (info->unk4 == 0) {
                    *(*((s32 **) 0x104010)) = 2;
                } else {
                    *(*((s32 **) 0x104010)) = 1;
                }
                gMcUpdateFrames = 0;
            }
        }
        while (0); /* matching quirk */
            break;
        case 1:
        case 6:
            if ((*(*((s32 **) 0x104010))) != 0) {
            if ((gMcWork[slot].unk4C != 1) || (gMcWork[slot].unk2 != 1)) {
                *(*((s32 **) 0x104010)) = 0;
            }
        }
            break;
    }
    if (((*(*((s32 **) 0x104010))) == 1) || ((*(*((s32 **) 0x104010))) == 2)) {
        if (gMcUpdateFrames >= 15) {
            if (slot) {
                *(*((s32 **) 0x104010)) = 0;
            } else {
                *(*((s32 **) 0x104010)) = 0;
            }
        }
    }
    switch (gMcOperation) {
        case 0:
            do {
            if (info->unk4C != 0) {
                gMcOperation = 1;
            }
        }
        while (0); /* matching quirk */
            break;
        case 1:
            SaveFileName(file, name);
            if (info->unk4C == 0) {
            gMcOperation = 0;
        }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (mcStat(slot) == 0) {
            gMcOperation = 6;
        }
            break;
        case 6:
            if (gMenuCardStep == 1) {
            gMenuCardStep = 2;
        }
            break;
    }
}
