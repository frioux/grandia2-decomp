/* Sound cue lists played along with motions. */
#include "common.h"
#include "slots.h"
#include "field_mdlpool.h"

typedef struct {
    s8 type;
    s8 pad;
    s16 id;
} Cue;

/* what a step of a cue list does */
#define CUE_NONE 0
#define CUE_SOUND 1
#define CUE_WAKE_OCC 2      /* wakes an occasion object */
#define CUE_WAKE_OCCS 3     /* and one of the second kind */
#define CUE_SOUND_401 4

typedef struct {
    s16 key;            /* SndCueListFind's */
    s16 count;
    Cue cues[1];
} CueList;

typedef struct {
    s16 count;
    u8 pad2[0x2];
    CueList *lists[1];
} CueListTable;

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);
extern void OccWake(s32);
extern void OccsWake(s32);

/* The cues of the motion a model is in. */
void *SndCueListForMotion(ChrModel *model) {
    ChrMotionEntry *e;
    s32 i;

    if (model == 0 || (e = !(model->motion & CHR_MOTION_SECOND) ? model->source->motions : model->source->motions2) == 0) {
        return 0;
    }
    for (i = 0; e[i].number != 0; i++) {
        if (e[i].number == model->motion) {
            return e[i].cues;
        }
    }
}

CueList *SndCueListFind(CueListTable *table, s32 key) {
    s32 i;

    for (i = 0; i < table->count; i++) {
        if (table->lists[i]->key == key) {
            return table->lists[i];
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
        case CUE_NONE:
            break;
        case CUE_SOUND:
            SndPlay(SndAlloc(cue->id), cue->id);
            break;
        case CUE_WAKE_OCC:
            OccWake(cue->id);
            break;
        case CUE_WAKE_OCCS:
            OccsWake(cue->id);
            break;
        case CUE_SOUND_401:
            SndPlay(SndAlloc(0x191), 0x191);
            break;
        }
    }
}
