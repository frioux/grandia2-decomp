#include "common.h"

typedef struct  {
    u8 pad0[0x12];
    s16 ids[3];
    u8 pad18[0xA8];
} S229428Entry;
typedef struct  {
    s32 count;
    S229428Entry *entries;
} S23B2C0;
typedef struct  {
    u8 pad0[4];
    u16 flags;
    u8 pad6[2];
    s32 count;
} S229428;
extern S23B2C0 *gParticleEmitterList;
extern void ParticleUpdateFromEmitter();

void ParticleUpdate(s32 id, S229428 *obj) {
    S229428Entry *e;
    s32 n;
    s32 i;
    s32 j;
    s32 found;
    s16 *ids;
    if (obj->flags & 1) {
        n = gParticleEmitterList->count;
        for (i = 0; i < n; i++) {
            found = 0;
            e = &gParticleEmitterList->entries[i];
            ids = e->ids;
            for (j = 0; j < 3; j++) {
                if ((*(ids++)) == id) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                ParticleUpdateFromEmitter(obj, e);
            }
        }
        obj->count++;
    }
}
