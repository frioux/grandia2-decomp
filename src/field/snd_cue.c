/* Sound cue lists played along with motions. */
#include "common.h"
#include "slots.h"
#include "field_pad.h"

typedef struct {
    s32 id;
    u8 unk4[0x8];
    s32 value;
} SubEntry;

typedef struct {
    u8 unk0[0xC];
    SubEntry *first;
    SubEntry *second;
} SubSet;

typedef struct {
    u8 unk0[0x38];
    u16 kind;
    u8 unk3A[0x2];
    SubSet *set;
} SubOwner;

typedef struct {
    s16 id;
} Item;

typedef struct {
    s16 count;
    u8 unk2[0x2];
    Item *items[1];
} ItemList;

typedef struct {
    s8 type;
    s8 pad;
    s16 id;
} Cue;

typedef struct {
    s16 pad;
    s16 count;
    Cue cues[1];
} CueList;

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);
extern void OccWake(s32);
extern void OccsWake(s32);

s32 SndCueListForMotion(SubOwner *o) {
    SubEntry *e;
    s32 i;

    if (o == 0 || (e = !(o->kind & 0x80) ? o->set->first : o->set->second) == 0) {
        return 0;
    }
    for (i = 0; e[i].id != 0; i++) {
        if (e[i].id == (s16)o->kind) {
            return e[i].value;
        }
    }
}

Item *SndCueListFind(ItemList *list, s32 id) {
    s32 i;

    for (i = 0; i < list->count; i++) {
        if (list->items[i]->id == id) {
            return list->items[i];
        }
    }
    return NULL;
}

void SndCueListPlay(CueList *list) {
    s32 i;
    Cue *cue;

    for (i = 0; i < list->count; i++) {
        cue = &list->cues[i];
        switch (cue->type) {
        case 0:
            break;
        case 1:
            SndPlay(SndAlloc(cue->id), cue->id);
            break;
        case 2:
            OccWake(cue->id);
            break;
        case 3:
            OccsWake(cue->id);
            break;
        case 4:
            SndPlay(SndAlloc(0x191), 0x191);
            break;
        }
    }
}
