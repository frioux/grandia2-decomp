/* Townspeople's behaviour: sounds, the AI of the special kinds, sight of the leader and the tenant areas. */
#include "common.h"
#include "slots.h"
#include "field_tenant.h"
#include "field_heap.h"
#include "field_save.h"
#include "snd_manager.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

extern void SndFree(s32);
extern s32 gChrTenantSpecialSounds[];
extern s32 gChrTenantSpecialSounds2[];
SndManager *SndGetManager(void);
s32 ChrTenantCheckLeaveArea(TenantChr *, s32);
s32 ChrTenantAiUpdate(TenantChr *, s32);
s32 ObjSetMotionNumberTenantAiModel(FieldActorModel *, s16);
s32 ChrMotIsEnd(FieldActorModel *);
void ChrTenantOpFleeLeader(s32, TenantChr *, s32, s32);
void ChrTenantOpWalkToLeaderLocal(s32, TenantChr *, s32, s32);
s32 ChrTurnToPlayer(TenantChr *);
s32 ChrTenantSoundPlayAt(s16, f32 *);

/* Frees the sound in the slot, if there is one. */
void ChrTenantSoundFree(s32 slot) {
    s32 *sound = &gChrTenantSpecialSounds[slot];

    if (*sound != -1) {
        SndFree(*sound);
        *sound = -1;
    }
}

/* frees the companion's other sound */
void ChrTenantSoundFreeSecond(s32 slot) {
    s32 *sound = &gChrTenantSpecialSounds2[slot];

    if (*sound != -1) {
        SndFree(*sound);
        *sound = -1;
    }
}

/* Moves the companion that follows the leader and plays its sounds. */
void ChrTenantAiUpdateSpecial(TenantChr *c, s32 motion) {
    Vec4 d;
    Vec4 unused; /* matching quirk: the frame has room for it */
    SaveStatus *g = gSaveData; /* varArea64C counts each companion's mood */
    FieldActor *p;
    SndManager *v;
    SndSlot *voice;
    FieldActorModel *m;
    f32 len;
    s32 k = c->no - 0xF0;
    s32 frame = (s32)c->model->frame;
    s32 mood;

    v = SndGetManager();
    if (gChrTenantSpecialSounds[k] != -1) {
        voice = &v->slots[gChrTenantSpecialSounds[k]];
        if (voice->state != 3) {
            gChrTenantSpecialSounds[k] = -1;
        }
    }
    if (gChrTenantSpecialSounds2[k] != -1) {
        voice = &v->slots[gChrTenantSpecialSounds2[k]];
        if (voice->state != 3) {
            gChrTenantSpecialSounds2[k] = -1;
        }
    }
    if ((c->aiState != TENANT_AI_FIRST && (c->aiFlags & 2)) || ChrTenantCheckLeaveArea(c, motion)) {
        c->state = 0;
        c->pc = -1;
        c->wait = 0;
        c->aiState = TENANT_AI_TURN_BACK;
        motion = c->scripts[c->set][TENANT_AI_TURN_BACK];
        ChrTenantSoundFree(k);
        c->speed = 0;
        c->vel[0] = 0;
        c->vel[1] = 0;
        c->vel[2] = 0;
    }
    if (c->aiState == TENANT_AI_FIRST) {
        ChrTenantAiUpdate(c, c->scripts[c->set][TENANT_AI_FIRST]);
        return;
    }
    if (c->aiState == TENANT_AI_TURN_BACK) {
        if (c->pc == -1) {
            if (c->model->motion != 5) {
                c->flags |= TENANT_POSED;
                ObjSetMotionNumberTenantAiModel(c->model, 5);
                c->model->frame = 0;
            } else if (ChrMotIsEnd(c->model)) {
                c->pc = 0;
                c->state = 0;
                c->flags &= 0xFFFF & ~TENANT_POSED;
                c->wait = 0;
                ChrTenantAiUpdate(c, c->scripts[c->set][TENANT_AI_TURN_BACK]);
            }
        } else {
            c->flags &= 0xFFFF & ~TENANT_POSED;
            ChrTenantAiUpdate(c, c->scripts[c->set][TENANT_AI_TURN_BACK]);
        }
    } else {
        c->speed = 0;
        c->vel[0] = 0;
        c->vel[1] = 0;
        c->vel[2] = 0;
        p = PartyMemberGet(0);
        d.x = p->model->pos[0] - c->model->pos[0];
        d.y = p->model->pos[1] - c->model->pos[1];
        d.z = p->model->pos[2] - c->model->pos[2];
        len = (*(f32 (**)(Vec4 *, Vec4 *))njInnerProductSlot)(&d, &d);
        len = njSqrt(len);
        if (c->aiState == TENANT_AI_NOTICED && c->wait > 0) {
            motion = c->scripts[c->set][c->aiState];
            if (c->state == 0xC) {
                ChrTenantOpFleeLeader(motion, c, 0x14, 0x1E);
            }
            if (c->state == 0x7B) {
                ChrTenantOpWalkToLeaderLocal(motion, c, 0x14, 0x1E);
            }
        } else if (len <= 400.0f) {
            mood = (s8)g->varArea64C[c->no - 0xF0];
            if (mood >= 5) {
                ChrTurnToPlayer(c);
                c->model->ang[1] = (c->dir - 0x8000) & 0xFFFF;
                if (c->model->motion != 9) {
                    c->flags |= TENANT_POSED;
                    ObjSetMotionNumberTenantAiModel(c->model, 9);
                    c->model->frame = 0;
                }
            } else if (mood > 0 || g->itemCount[12] > 0) {
                ChrTurnToPlayer(c);
                c->model->ang[1] = (c->dir - 0x8000) & 0xFFFF;
                if (c->model->motion != 8) {
                    c->flags |= TENANT_POSED;
                    ObjSetMotionNumberTenantAiModel(c->model, 8);
                    c->model->frame = 0;
                }
            } else {
                c->state = 0;
                c->flags &= 0xFFFF & ~TENANT_POSED;
                c->pc = 0;
                c->wait = 0;
                c->aiState = TENANT_AI_NOTICED;
                ChrTenantOpFleeLeader(motion, c, 0x14, 0x1E);
            }
        } else if (len <= 800.0f) {
            if ((s8)g->varArea64C[c->no - 0xF0] > 0 || g->itemCount[12] > 0) {
                if (p->status == 3) {
                    ChrTurnToPlayer(c);
                    c->model->ang[1] = (c->dir - 0x8000) & 0xFFFF;
                    if (c->model->motion != 5) {
                        c->flags |= TENANT_POSED;
                        ObjSetMotionNumberTenantAiModel(c->model, 5);
                        c->model->frame = 0;
                    }
                } else {
                    c->state = 0;
                    c->flags &= 0xFFFF & ~TENANT_POSED;
                    c->pc = 0;
                    c->wait = 0;
                    c->aiState = TENANT_AI_NOTICED;
                    ChrTenantOpWalkToLeaderLocal(motion, c, 0x14, 0x1E);
                    ChrTenantSoundFree(k);
                    gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3BB, c->model->pos);
                }
            } else if (p->status == 3) {
                c->state = 0;
                c->flags &= 0xFFFF & ~TENANT_POSED;
                c->pc = 0;
                c->wait = 0;
                c->aiState = TENANT_AI_NOTICED;
                ChrTenantOpFleeLeader(motion, c, 0x14, 0x1E);
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B9, c->model->pos);
            } else if (c->model->motion != 0xA) {
                ChrTurnToPlayer(c);
                c->model->ang[1] = (c->dir - 0x8000) & 0xFFFF;
                c->flags |= TENANT_POSED;
                ObjSetMotionNumberTenantAiModel(c->model, 0xA);
                c->model->frame = 0;
            }
        } else {
            c->aiState = TENANT_AI_ROUTINE;
            c->flags &= 0xFFFF & ~TENANT_POSED;
            ChrTenantAiUpdate(c, c->scripts[c->set][TENANT_AI_ROUTINE]);
        }
    }
    if (c->flags & TENANT_POSED) {
        switch (c->model->motion) {
        case 5:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3BA, c->model->pos);
            } else if (c->model->frame == 15.0f || c->model->frame == 33.0f || c->model->frame == 43.0f
                       || c->model->frame == 62.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3C0, c->model->pos);
            }
            break;
        case 8:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B7, c->model->pos);
            } else if (c->model->frame == 20.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3C1, c->model->pos);
            } else if (c->model->frame == 45.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B8, c->model->pos);
            }
            break;
        case 9:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B7, c->model->pos);
            } else if (c->model->frame == 20.0f || c->model->frame == 35.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3C1, c->model->pos);
            } else if (c->model->frame == 62.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B8, c->model->pos);
            }
            break;
        case 0xA:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3BC, c->model->pos);
            } else if (c->model->frame == 50.0f || c->model->frame == 66.0f || c->model->frame == 76.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3BE, c->model->pos);
            }
            break;
        }
    } else {
        /* steps */
        switch (c->model->motion) {
        case 3:
        case 4:
            if (frame % 18 == 0) {
                ChrTenantSoundFree(k);
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3BD, c->model->pos);
            }
            break;
        }
    }
}

/* Says whether an enemy can see the leader: in range and inside its field of
 * view. */
s32 ChrTenantCanSeeLeader(TenantChr *o) {
    Vec4 d;
    FieldActorModel *p;
    f32 ax, az, dist, facing, len, angle, diff;

    if (!(o->record->senses & TENANT_SENSE_SIGHT) || o->record->range == 0 || o->record->fov == 0) {
        return 0;
    }
    if (!(o->flags & TENANT_SHOWN)) {
        return 0;
    }
    if (o->flags & TENANT_POSED) {
        return 0;
    }
    if (o->flags & TENANT_GROUND_ASIDE) {
        return 0;
    }
    p = PartyMemberGet(0)->model;
    d.x = p->pos[0] - o->model->pos[0];
    ax = __builtin_fabsf(d.x);
    d.y = p->pos[1] - o->model->pos[1];
    d.z = p->pos[2] - o->model->pos[2];
    az = __builtin_fabsf(d.z);
    dist = njSqrt(ax * ax + az * az);
    if (o->record->range + o->radius < dist) {
        return 0;
    }
    facing = 180.0f - (f32)((double)o->model->ang[1] * 360.0 * (1.0 / 65536.0));
    d.z = -d.z;
    len = (*(f32 (**)(Vec4 *, Vec4 *))njInnerProductSlot)(&d, &d);
    len = njSqrt(len);
    if (len > 0.0f) {
        angle = (s32)((double)asinf(d.x / len) * 65536.0 / 6.283184);
        if (d.z < 0.0f) {
            angle = 32768.0f - angle;
        }
    }
    diff = (f32)((double)angle * 360.0 * (1.0 / 65536.0)) - facing;
    if (diff < -360.0f) {
        diff += 360.0f;
    }
    if (360.0f < diff) {
        diff -= 360.0f;
    }
    if (180.0f < diff) {
        diff = 360.0f - diff;
    }
    if (diff < -180.0f) {
        diff = -360.0f - diff;
    }
    if (o->record->fov / 2 < __builtin_fabsf(diff)) {
        return 0;
    }
    if ((o->flags & TENANT_GROUND) && 200.0f < d.y) {
        return 0;
    }
    return 1;
}

/* the map's table of tenant areas */
void ChrTenantAreaAlloc(s32 count) {
    chrTenantAreas->count = count;
    if (count != 0) {
        ChrTenantArea *areas = FldMemAlloc(count * sizeof(ChrTenantArea));

        if (areas != NULL) {
            chrTenantAreas->areas = areas;
            return;
        }
        chrTenantAreas->count = 0;
        chrTenantAreas->areas = NULL;
    }
}

/* an area, or NULL */
ChrTenantArea *ChrTenantAreaGet(s32 index) {
    if (index < 0 || index >= chrTenantAreas->count) {
        return NULL;
    }
    return &chrTenantAreas->areas[index];
}

/* sets the count of areas, at most 157 */
s32 ChrTenantAreaSetUsed(u32 count) {
    if (count >= 0x9E) {
        chrTenantAreas->count = 0x9D;
        return 0;
    }
    chrTenantAreas->count = count;
    return 1;
}

/* whether a place is inside the box x0, z0, x1, z1 */
s32 ChrTenantAreaContains(f32 *p, f32 *box) {
    f32 x0 = box[0];
    f32 z0 = box[1];
    f32 x1 = box[2];
    f32 z1 = box[3];
    f32 t;
    f32 x, z;

    if (x1 < x0) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (z1 < z0) {
        t = z0;
        z0 = z1;
        z1 = t;
    }
    x = p[0];
    z = p[2];
    if (x < x0) {
        return 0;
    }
    if (x1 < x) {
        return 0;
    }
    if (z < z0) {
        return 0;
    }
    if (z1 < z) {
        return 0;
    }
    return 1;
}
