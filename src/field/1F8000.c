#include "common.h"

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);
extern void func_001E4080(s32);
extern void func_001F3008(s32);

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

void func_001F8000(CueList *list) {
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
            func_001E4080(cue->id);
            break;
        case 3:
            func_001F3008(cue->id);
            break;
        case 4:
            SndPlay(SndAlloc(0x191), 0x191);
            break;
        }
    }
}

extern void func_001B51A8(s32);
extern void func_001F91E8(void);
extern s32 func_001F94E8(void);
extern s32 func_001FA3D8(void);
extern void func_00234A28(void);
extern s32 D_0023936C;
extern volatile s32 D_00239810;
extern s8 D_00239805;
extern s8 D_00239807;
extern s32 D_00239E90;
extern s8 D_00239ECD;
extern s32 D_0023A3A0;
extern s32 D_0023A3A4;
extern s32 gFieldPad;
extern char D_00244468[];
extern char D_00244478[];

/* The field's main function, which its entry jumps to: a frame until the tick
   or a flag says to leave, then the number of the program to run next. */
s32 func_001F80E0(s32 arg0, s32 arg1) {
    s32 start;

    func_00234A28();
    (*(void (**)(char *)) 0x103E40)(D_00244468);
    D_0023A3A4 = arg0;
    D_0023A3A0 = arg1;
    D_0023936C = 0;
    func_001F91E8();
    D_0023936C = 1;
    for (;;) {
        D_00239810 = 0;
        start = (*(s32 (**)(void)) 0x101828)();
        gFieldPad = (*(s32 (**)(s32)) 0x103E24)(1);
        if (func_001FA3D8() < 0) {
            break;
        }
        D_00239E90 = (*(s32 (**)(s32, s32)) 0x1017FC)(start, (*(s32 (**)(void)) 0x101828)());
        if (D_00239805 == 1) {
            break;
        }
        if (D_00239807 == 1) {
            while (D_00239810 == 0) {
                /* emits nothing; keeps the address in the register the disc has */
                if (D_00239805) {
                }
            }
        }
        (*(void (**)(void)) 0x103E04)();
        (*(void (**)(void)) 0x100AB0)();
    }
    (*(void (**)(s32)) 0x100A3C)(0);
    func_001F94E8();
    **(s32 **) 0x104010 = 0;
    func_001B51A8(0);
    (*(void (**)(char *, s32)) 0x103E40)(D_00244478, D_00239ECD | 0x10000);
    return D_00239ECD | 0x10000;
}
