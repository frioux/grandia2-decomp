/* Loading the map's particle emitters and particles. */
#include "common.h"
#include "field_model.h"
#include "field_party.h"
#include "field_tenant.h"
#include "field_particle.h"

#define TURNS(d) ((s32)((double)(d) * 65536.0 / 360.0))

/* a particle emitter as the map describes it */
typedef struct {
    u16 id;
    u16 flags;
    u16 emitTime;
    u16 restTime;
    u16 growTime;
    u16 fadeTime;
    s32 texture;
    u16 frames;
    u16 frameTime;
    f32 radius;
    f32 rate;           /* particles a frame */
    f32 alpha;
    f32 startScale;
    f32 endAlpha;
    s16 parentId;       /* of what it moves with */
    s16 parentPart;
    s16 life;
    s16 lifeRange;
    u16 winds[3];
    s16 parentKind;     /* 1: an object, 2: a tenant, 3: a party member */
    f32 size;
    f32 sizeRange;
    f32 speed;
    f32 speedRange;
    f32 angle[4];       /* pitch and its range, yaw and its range, in degrees */
    f32 shadowY;
    u8 pad5C[0x8];
    f32 pos[3];
} EmitterRecord;

/* a wind as the map describes it */
typedef struct {
    u16 number;
    u16 unk2;
    u16 kind;
    u16 pad6;
    f32 power;
    f32 powerSwing;
    f32 powerPeriod;
    f32 pitch;
    f32 pitchSwing;
    f32 pitchPeriod;
    f32 yaw;
    f32 yawSwing;
    f32 yawPeriod;
} WindRecord;

void ParticleEmitterSetCount(s32);
Emitter *ParticleEmitterGet(s32);
Particle *ParticleEmitterPiecesAlloc(s32);
ChrModel *FldObjGet(s32);
TenantChr *ChrTenantGetChecked(s32);
extern void ParticleWindSetCount(s32);
extern Wind *ParticleWindGet(s32);

/* Sets up the particle emitters from a map's descriptions of them. */
void ParticleEmitterLoad(EmitterRecord *records, s32 n) {
    s32 i, j;

    ParticleEmitterSetCount(n);
    for (i = 0; i < n; i++) {
        EmitterRecord *d = &records[i];
        Emitter *e = ParticleEmitterGet(i);
        ChrModel *model;
        FieldNode *part;

        e->pending = 0.0f;
        e->pad0 = 0x20;
        e->texture = d->texture;
        e->radius = d->radius;
        e->id = d->id;
        e->time = 0;
        e->rate = d->rate;
        e->emitTime = d->emitTime;
        e->restTime = d->restTime;
        e->count = e->rate * (d->life + (d->lifeRange >> 1));
        e->alpha = d->alpha;
        e->startScale = d->startScale;
        e->endAlpha = d->endAlpha;
        e->flags = d->flags | 0x10;
        e->winds[0] = d->winds[0];
        e->winds[1] = d->winds[1];
        e->winds[2] = d->winds[2];
        e->growTime = d->growTime;
        e->pos.x = d->pos[0];
        e->fadeTime = d->fadeTime;
        e->pos.y = d->pos[1];
        e->frames = d->frames;
        e->pos.z = d->pos[2];
        e->frameTime = d->frameTime;
        e->life = d->life;
        e->lifeRange = d->lifeRange;
        e->size = (s32)d->size;
        e->sizeRange = (s32)d->sizeRange;
        e->speed = d->speed;
        e->speedRange = d->speedRange;
        e->pitch = TURNS(d->angle[0]);
        e->pitchRange = TURNS(d->angle[1]);
        e->yaw = TURNS(d->angle[2]);
        e->yawRange = TURNS(d->angle[3]);
        e->particles = ParticleEmitterPiecesAlloc(e->count);
        if (e->particles == 0) {
            e->count = 0;
        }
        e->shadowY = d->shadowY;
        for (j = 0; j < e->count; j++) {
            Particle *p = &e->particles[j];

            p->flags = 0;
            p->pos.x = 0.0f;
            p->pos.y = 0.0f;
            p->pos.z = 0.0f;
            p->speed.x = 0.0f;
            p->speed.y = 0.0f;
            p->speed.z = 0.0f;
        }
        e->parent = 0;
        if (d->parentKind != 0) {
            PartTex *ring;

            switch (d->parentKind) {
            case 1:
                model = FldObjGet(d->parentId);
                break;
            case 2:
                model = ChrTenantGetChecked(d->parentId)->model;
                break;
            case 3:
                model = PartyGetMemberById(d->parentId)->model;
                break;
            }
            part = ChrModelFindPart(model, d->parentPart);
            if (part != 0) {
                ring = PartTexFind(part);
                if (ring == 0) {
                    ring = PartTexFindFree();
                    ring->part = part;
                    ring->owner = model;
                }
                e->parent = (EmitterParent *)ring;
                ring->uses++;
            }
        }
    }
}

/* Reads the map's winds. */
void ParticleWindLoad(WindRecord *records, s32 count) {
    s32 i;

    ParticleWindSetCount(count);
    for (i = 0; i < count; i++) {
        WindRecord *from = &records[i];
        Wind *to = ParticleWindGet(i);

        to->power = from->power;
        to->number = from->number;
        to->powerSwing = from->powerSwing;
        to->unk4 = from->unk2;
        to->powerPeriod = from->powerPeriod;
        to->kind = from->kind;
        to->time = 0;
        to->pitch = from->pitch;
        to->pitchSwing = from->pitchSwing;
        to->pitchPeriod = from->pitchPeriod;
        to->yaw = from->yaw;
        to->yawSwing = from->yawSwing;
        to->yawPeriod = from->yawPeriod;
    }
}
