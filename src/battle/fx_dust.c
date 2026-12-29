/* Dust thrown up from the ground: single puffs, and groups of them that spread
 * together, each with a shadow on the ground. */
#pragma oldas
#include "common.h"
#include "slots.h"
#include "btl_draw.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_unit.h"

#define DUST_PUFFS 128
#define DUST_GROUPS 32
#define RING_PUFFS 8
#define SPRAY_PUFFS 4

typedef struct {
    f32 fade;               /* 1 to 0; 0: free */
    f32 size;
    s32 kind;               /* +0x8: DUST_...; 0 when a group moves it */
    s32 time;
    NJS_VECTOR p;           /* +0x10 */
    s32 picture;            /* +0x1C */
} DustPuff;

/* what the groups begin with */
typedef struct {
    s32 kind;
    s32 time;
    NJS_VECTOR p;           /* +0x8 */
} DustGroup;

/* puffs that run out all around */
typedef struct {
    s32 kind;
    s32 time;
    NJS_VECTOR p;           /* +0x8 */
    f32 dx[RING_PUFFS];     /* +0x14: how far they get */
    f32 dz[RING_PUFFS];
    DustPuff *puffs[RING_PUFFS]; /* +0x54 */
} DustRing;

/* two pairs of puffs, back to the left and to the right */
typedef struct {
    s32 kind;
    s32 time;
    NJS_VECTOR p;           /* +0x8 */
    f32 dx[2];              /* +0x14 */
    f32 dz[2];
    DustPuff *puffs[SPRAY_PUFFS]; /* +0x24 */
} DustSpray;

extern DustPuff ptclBtlDustPool[DUST_PUFFS];
extern void *ptclBtlDustGroups[DUST_GROUPS];
extern u8 ptclBtlDustAnim[];
extern BtlTexList btlFlareTexList;

void PtclBtlDustPuffUpdate(DustPuff *puff);
void PtclBtlDustCloudUpdate(DustPuff *puff);
void PtclBtlDustRingUpdate(s32 index);
void PtclBtlDustSprayUpdate(s32 index);

void PtclBtlDustInit(void) {
    DustPuff *puff;
    void **group;
    s32 i;

    for (i = 0, puff = ptclBtlDustPool; i < DUST_PUFFS; i++, puff++) {
        puff->fade = 0.0f;
    }
    for (i = 0, group = ptclBtlDustGroups; i < DUST_GROUPS; i++, group++) {
        *group = NULL;
    }
}

void PtclBtlDustRelease(void) {
}

DustPuff *PtclBtlDustAlloc(void) {
    DustPuff *puff = ptclBtlDustPool;
    s32 i;

    for (i = 0; i < DUST_PUFFS; i++, puff++) {
        if (puff->fade <= 0.0f) {
            break;
        }
    }
    if (i >= DUST_PUFFS) {
        return NULL;
    }
    return puff;
}

s32 PtclBtlDustGroupFindFree(void) {
    s32 i;
    void **group = ptclBtlDustGroups;

    for (i = 0; i < DUST_GROUPS && *group != NULL; i++, group++) {
    }
    return i;
}

/* Throws up dust at a place; `unit` is needed for a spray only, which goes the
 * way it faces. */
void PtclBtlDustSpawn(s32 kind, Actor *unit, f32 x, f32 z) {
    switch (kind) {
    case DUST_PUFF: {
        DustPuff *puff = PtclBtlDustAlloc();

        if (puff != NULL) {
            puff->kind = kind;
            puff->fade = 1.0f;
            puff->size = 40.0f;
            puff->time = 0;
            puff->p.x = x + (RANDOM() - 0.5f) * 20.0f;
            puff->p.y = 40.0f;
            puff->p.z = z + (RANDOM() - 0.5f) * 20.0f;
            puff->picture = 0;
        }
        break;
    }
    case DUST_CLOUD: {
        DustPuff *puff = PtclBtlDustAlloc();

        if (puff != NULL) {
            puff->kind = kind;
            puff->time = 0;
            puff->fade = 1.0f;
            puff->size = 100.0f;
            puff->p.x = x + (RANDOM() - 0.5f) * 20.0f;
            puff->p.y = 80.0f;
            puff->p.z = z + (RANDOM() - 0.5f) * 20.0f;
            puff->picture = 0;
        }
        break;
    }
    case DUST_RING: {
        DustRing *ring;
        s32 slot;
        s32 i;

        slot = PtclBtlDustGroupFindFree();
        if (slot < DUST_GROUPS) {
            ptclBtlDustGroups[slot] = ring = BattleAlloc(sizeof(DustRing));
            ring->kind = kind;
            ring->time = 0;
            ring->p.x = x + (RANDOM() - 0.5f) * 20.0f;
            ring->p.y = 40.0f;
            ring->p.z = z + (RANDOM() - 0.5f) * 20.0f;
            for (i = 0; i < RING_PUFFS; i++) {
                DustPuff *puff = PtclBtlDustAlloc();

                ring->puffs[i] = puff;
                if (puff == NULL) {
                    for (; i < RING_PUFFS; i++) {
                        ring->puffs[i] = NULL;
                    }
                    break;
                }
                puff->kind = 0;
                puff->picture = 0;
                puff->fade = 1.0f;
                puff->size = 40.0f;
                puff->p = ring->p;
                ring->dx[i] = njSin((s32)(RANDOM() * 65536.0f)) * 128.0f;
                ring->dz[i] = njCos((s32)(RANDOM() * 65536.0f)) * 128.0f;
            }
        }
        break;
    }
    case DUST_SPRAY: {
        DustSpray *spray;
        s32 slot;
        s32 i;

        slot = PtclBtlDustGroupFindFree();
        if (slot < DUST_GROUPS) {
            ptclBtlDustGroups[slot] = spray = BattleAlloc(sizeof(DustSpray));
            spray->kind = kind;
            spray->time = 0;
            spray->p.x = x + njSin(unit->angle) * 50.0f + (RANDOM() - 0.5f) * 20.0f;
            spray->p.y = 40.0f;
            spray->p.z = z + njCos(unit->angle) * 50.0f + (RANDOM() - 0.5f) * 20.0f;
            spray->dx[0] = njSin(unit->angle - 0x6000) * 128.0f;
            spray->dz[0] = njCos(unit->angle - 0x6000) * 128.0f;
            spray->dx[1] = njSin(unit->angle + 0x6000) * 128.0f;
            spray->dz[1] = njCos(unit->angle + 0x6000) * 128.0f;
            for (i = 0; i < SPRAY_PUFFS; i++) {
                DustPuff *puff = spray->puffs[i] = PtclBtlDustAlloc();

                if (puff == NULL) {
                    for (; i < SPRAY_PUFFS; i++) {
                        spray->puffs[i] = NULL;
                    }
                    break;
                }
                puff->fade = 1.0f;
                if (i & 1) {
                    puff->size = 60.0f;
                } else {
                    puff->size = 40.0f;
                }
                puff->kind = 0;
                puff->picture = 0;
                puff->p = spray->p;
            }
        }
        break;
    }
    }
}

void PtclBtlDustUpdate(void) {
    DustPuff *puff;
    s32 i;
    s32 j;

    for (i = 0; i < DUST_GROUPS; i++) {
        if (ptclBtlDustGroups[i] != NULL) {
            switch (((DustGroup *)ptclBtlDustGroups[i])->kind) {
            case DUST_RING:
                PtclBtlDustRingUpdate(i);
                break;
            case DUST_SPRAY:
                PtclBtlDustSprayUpdate(i);
                break;
            }
        }
    }
    for (j = 0, puff = ptclBtlDustPool; j < DUST_PUFFS; j++, puff++) {
        if (!(puff->fade <= 0.0f) && puff->kind > 0) {
            switch (puff->kind) {
            case DUST_PUFF:
                PtclBtlDustPuffUpdate(puff);
                break;
            case DUST_CLOUD:
                PtclBtlDustCloudUpdate(puff);
                break;
            }
        }
    }
}

/* Draws the puffs, then their shadows. */
void PtclBtlDustDraw(void) {
    BtlSprite sprite;
    BtlTexVertex quad[4];
    DustPuff *puff;
    s32 i;
    s32 j;
    f32 x, z;
    f32 size;

    sprite.tlist = &btlFlareTexList;
    sprite.tanim = ptclBtlDustAnim;
    sprite.ang = 0;
    for (i = 0; i < DUST_PUFFS; i++) {
        if (ptclBtlDustPool[i].fade <= 0.0f) {
            continue;
        }
        sprite.sx = sprite.sy = ptclBtlDustPool[i].size;
        sprite.p = ptclBtlDustPool[i].p;
        njDrawSprite3D(&sprite, ptclBtlDustPool[i].picture, 0x30);
    }
    njSetTexture(&btlFlareTexList);
    njSetTextureNum(0);
    njDrawTexture3DExStart(1);
    quad[0].u = quad[0].v = quad[1].u = quad[2].v = 0.0f;
    quad[1].v = quad[2].u = quad[3].u = quad[3].v = 1.0f;
    quad[0].y = quad[1].y = quad[2].y = quad[3].y = 0.01f;
    quad[0].color = envStageParam.shadowRed + envStageParam.shadowGreen + envStageParam.shadowBlue;
    for (j = 0, puff = ptclBtlDustPool; j < DUST_PUFFS; j++, puff++) {
        if (puff->fade <= 0.0f) {
            continue;
        }
        quad[0].color &= 0xFFFFFF;
        quad[0].color += (u32)(puff->fade * 2415919104.0f) & 0xFF000000;
        quad[1].color = quad[2].color = quad[3].color = quad[0].color;
        x = puff->p.x;
        size = puff->size;
        z = puff->p.z;
        quad[0].x = quad[3].x = x;
        quad[1].z = quad[2].z = z;
        quad[1].x = x + size;
        quad[2].x = x - size;
        quad[0].z = z + size;
        quad[3].z = z - size;
        njDrawTexture3DExSetData(quad, 4);
    }
    njDrawTexture3DExEnd();
}

void PtclBtlDustPuffUpdate(DustPuff *puff) {
    puff->picture = puff->time >> 1;
    puff->time++;
    puff->fade -= 1.0f / 48.0f;
}

void PtclBtlDustCloudUpdate(DustPuff *puff) {
    puff->picture = puff->time >> 1;
    puff->fade -= 1.0f / 48.0f;
    if (++puff->time < 32) {
        puff->size += 2.5f;
    }
    puff->p.y += 2.0f;
}

/* Moves the puffs of a ring, and frees it after 24 frames. */
void PtclBtlDustRingUpdate(s32 index) {
    DustRing *ring = ptclBtlDustGroups[index];
    f32 reach = njSin((s32)(ring->time * (65536.0f / 4 / 24)));
    DustPuff *puff;
    s32 i;
    s32 j;

    for (i = 0; i < RING_PUFFS; i++) {
        puff = ring->puffs[i];
        if (puff != NULL) {
            puff->p.x = ring->p.x + ring->dx[i] * reach;
            puff->p.z = ring->p.z + ring->dz[i] * reach;
            puff->picture = ring->time;
            puff->fade -= 1.0f / 24.0f;
        }
    }
    if (++ring->time >= 24) {
        for (j = 0; j < RING_PUFFS; j++) {
            if (ring->puffs[j] != NULL) {
                ring->puffs[j]->fade = 0.0f;
            }
        }
        BattleFree(ptclBtlDustGroups[index]);
        ptclBtlDustGroups[index] = NULL;
    }
}

/* Moves the puffs of a spray, and frees it after 24 frames. */
void PtclBtlDustSprayUpdate(s32 index) {
    DustSpray *spray = ptclBtlDustGroups[index];
    DustPuff *puff;
    s32 i;
    s32 j;

    for (i = 0; i < SPRAY_PUFFS; i++) {
        puff = spray->puffs[i];
        if (puff != NULL) {
            puff->p.x = spray->p.x + spray->dx[i / 2] * njSin((s32)(spray->time * (65536.0f / 4 / 24)));
            puff->p.z = spray->p.z + spray->dz[i / 2] * njSin((s32)(spray->time * (65536.0f / 4 / 24)));
            if (i & 1) {
                puff->p.x += spray->dx[i / 2] * 0.25f;
                puff->p.z += spray->dz[i / 2] * 0.25f;
            }
            puff->fade -= 1.0f / 24.0f;
            puff->picture = spray->time;
        }
    }
    if (++spray->time >= 24) {
        for (j = 0; j < SPRAY_PUFFS; j++) {
            if (spray->puffs[j] != NULL) {
                spray->puffs[j]->fade = 0.0f;
            }
        }
        BattleFree(ptclBtlDustGroups[index]);
        ptclBtlDustGroups[index] = NULL;
    }
}
