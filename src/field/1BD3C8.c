#include "common.h"

extern s32 gMenuMemberPanelFlags;

typedef struct {
    s32 unk0[2];
} Pair;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    Pair unk10;
    Pair unk18;
} Entry;
extern Entry gMenuMemberPanels[4];

void MenuMemberPanelsShow(s32 arg0) {
    if (arg0 == 0) {
        gMenuMemberPanelFlags |= 0x1000;
        return;
    }
    gMenuMemberPanelFlags &= 0xFFF;
}

void MenuMemberPanelSetState(s32 slot, s32 kind, s32 value) {
    Entry *entry;
    s32 i;

    if (slot < 4) {
        entry = &gMenuMemberPanels[slot];
        i = 3;
    } else {
        i = 0;
        entry = gMenuMemberPanels;
    }
    for (; i < 4; i++, entry++) {
        if (entry->unk0 != kind) {
            entry->unk0 = kind;
            entry->unk8 = 0;
            entry->unk18 = entry->unk10;
        }
        entry->unk4 = value;
    }
}
