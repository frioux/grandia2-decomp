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
