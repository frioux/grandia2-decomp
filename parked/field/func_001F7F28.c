/* not yet matching: a motion's data by the actor's motion number. */
#include "common.h"

typedef struct {
    s32 id;
    s32 pad4[2];
    void *data;
} MotionEntry;

typedef struct {
    u8 pad0[0xC];
    MotionEntry *first;
    MotionEntry *second;
} MotionSet;

typedef struct {
    u8 pad0[0x38];
    u16 motion;
    u8 pad3A[2];
    MotionSet *set;
} Actor;

void *func_001F7F28(Actor *actor) {
    if (actor != NULL) {
        u16 motion = actor->motion;
        MotionEntry *table = (motion & 0x80) ? actor->set->second : actor->set->first;

        if (table != NULL) {
            s32 i;

            for (i = 0; table[i].id != 0; i++) {
                if (table[i].id == (s16) motion) {
                    return table[i].data;
                }
            }
        }
    }
    return NULL;
}
