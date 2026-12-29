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
extern void MenuCardBeepSet(s32);
extern void FieldSystemInit(void);
extern s32 FieldShutdown(void);
extern s32 FieldFrameTick(void);
extern void func_00234A28(void);
extern s32 gFieldSystemInitDone;
extern volatile s32 gFieldVSyncCount;
extern s8 gFieldExit;
extern s8 gFixed30Fps;
extern s32 gPerfFrameTicks;
extern s8 gFieldNextProgram;
extern s32 gFieldArgData;
extern s32 gFieldProgramArg;
extern char gFieldMainEnterFormat[];
extern char gFieldMainExitFormat[];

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

/* The field's main function, which its entry jumps to: a frame until the tick
   or a flag says to leave, then the number of the program to run next. */
s32 FieldMain(s32 arg0, s32 arg1) {
    s32 start;

    func_00234A28();
    (*(void (**)(char *)) scePrintfSlot)(gFieldMainEnterFormat);
    gFieldProgramArg = arg0;
    gFieldArgData = arg1;
    gFieldSystemInitDone = 0;
    FieldSystemInit();
    gFieldSystemInitDone = 1;
    for (;;) {
        gFieldVSyncCount = 0;
        start = syTmrGetCount();
        gFieldPad = (*(s32 (**)(s32)) padGetPeripheralSlot)(1);
        if (FieldFrameTick() < 0) {
            break;
        }
        gPerfFrameTicks = syTmrDiffCount(start, syTmrGetCount());
        if (gFieldExit == 1) {
            break;
        }
        if (gFixed30Fps == 1) {
            while (gFieldVSyncCount == 0) {
                /* emits nothing; keeps the address in the register the disc has */
                if (gFieldExit) {
                }
            }
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    }
    njSetVSyncFunction(0);
    FieldShutdown();
    **(s32 **) 0x104010 = 0;
    MenuCardBeepSet(0);
    (*(void (**)(char *, s32)) scePrintfSlot)(gFieldMainExitFormat, gFieldNextProgram | 0x10000);
    return gFieldNextProgram | 0x10000;
}
