/* Loading the map's camera settings. */
#include "common.h"

typedef struct {
    s16 kind;
    u8 unk2[0x2];
    u16 flags;
    s16 track;
    f32 near;
    f32 far;
    f32 depth;
    s32 value;
    f32 angle[2];
    f32 dist[7];
    s32 colors[3];
    u8 first[5];
    u8 unk4D[0x3];
    u8 second[5];
} Src;

typedef struct {
    u8 first;
    u8 second;
} Pair;

typedef struct {
    u8 unk0[0x4];
    s32 value;
    u16 kind;
    u16 flags;
    f32 depth;
    f32 angle[2];
    f32 dist[7];
    s32 colors[3];
    Pair pairs[5];
    u8 unk4A[0x2];
    s32 unk4C;
} Cam;

extern s32 gFieldLightPresetData;
Cam *FldCamConfigGet(void);
void PartyFootstepSetSound(s32);
void SndSetDistanceScale(f32);
void SndSetDepthScale(f32);

/* Sets up the camera from a map's description of it. */
void FldCamConfigLoad(Src *s) {
    Cam *c = FldCamConfigGet();
    s32 i;

    c->kind = s->kind;
    c->value = s->value;
    c->flags = s->flags;
    c->depth = s->depth;
    PartyFootstepSetSound(s->track);
    SndSetDistanceScale(s->near);
    SndSetDepthScale(s->far);
    for (i = 0; i < 2; i++) {
        c->angle[i] = s->angle[i];
        while (c->angle[i] < -180.0f) {
            c->angle[i] = (double)c->angle[i] + 360.0;
        }
        while (180.0f < c->angle[i]) {
            c->angle[i] = (double)c->angle[i] - 360.0;
        }
    }
    c->dist[0] = s->dist[0];
    c->unk4C = gFieldLightPresetData;
    c->dist[1] = s->dist[1];
    c->dist[2] = s->dist[2];
    c->dist[3] = s->dist[3];
    c->dist[4] = s->dist[4];
    c->dist[5] = s->dist[5];
    c->dist[6] = s->dist[6];
    for (i = 0; i < 3; i++) {
        c->colors[i] = s->colors[i];
    }
    for (i = 0; i < 5; i++) {
        c->pairs[i].first = s->first[i];
        c->pairs[i].second = s->second[i];
    }
}
