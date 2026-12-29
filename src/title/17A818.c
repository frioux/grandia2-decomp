#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[2];
    u16 unk2;
    s32 unk4;
    u8 unk8[0x44];
    s32 state;
    u8 unk50[0xC];
} Card17A818;

extern u32 gCardState;
extern Card17A818 *gCardPorts;
extern s32 gCardScreenPhase;
extern s32 gCardLampFrames;
extern Card17A818 *CardGetPort(s32);
extern void CardFileName(s32, u8 *);

void CardUpdate(s32 port, s32 index) {
    u8 name[0x20];
    Card17A818 *card;
    s32 value;

    gCardLampFrames++;
    card = CardGetPort(port);
    switch (gCardState) {
    case 2:
    case 3:
    case 4:
    case 5:
        value = 3; /* matching quirk */
        **(s32 **)0x104010 = value;
__asm__ volatile("" : : : "$2");
        if (mcStat(port) == 0) {
            if (card->unk4 == 0) {
                **(s32 **)0x104010 = 2;
            } else {
                **(s32 **)0x104010 = 1;
            }
            gCardLampFrames = 0;
        }
        break;
    case 1:
    case 6:
        if (**(s32 **)0x104010 != 0) {
            if (gCardPorts[port].state != 1 || gCardPorts[port].unk2 != gCardPorts[port].state) {
                **(s32 **)0x104010 = 0;
            }
        }
        break;
    }
    value = **(s32 **)0x104010;
    if ((u32)(value - 1) < 2 && gCardLampFrames >= 0xF) {
        **(s32 **)0x104010 = 0;
    }
    switch (gCardState) {
    case 0:
        if (card->state != 0) {
            gCardState = 1;
        }
        break;
    case 1:
        CardFileName(index & 0xFF, name);
        if (card->state == 0) {
            gCardState = 0;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (mcStat(port) == 0) {
            gCardState = 6;
        }
        break;
    case 6:
        if (gCardScreenPhase == 1) {
            gCardScreenPhase = 2;
        }
        break;
    }
}
