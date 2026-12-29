/* Loading the map's particle emitters and the winds that blow on them. */
#include "common.h"
#include "field_obj.h"
#include "field_particle.h"
#include "field_party.h"
#include "field_tenant.h"

#define TURNS(degrees) ((s32) ((double) (degrees) * 65536.0 / 360.0))

ChrModel *FldObjGet(s32);
TenantChr *ChrTenantGetChecked(s32);

/* Sets up the particle emitters from a map's descriptions of them. */
void ParticleEmitterLoad(EmitterDesc *descs, s32 count) {
    s32 i, j;

    ParticleEmitterSetCount(count);
    for (i = 0; i < count; i++) {
        EmitterDesc *desc = &descs[i];
        ParticleEmitter *emitter = ParticleEmitterGet(i);
        ChrModel *model;
        FieldNode *part;

        emitter->pending = 0.0f;
        emitter->unk0 = 0x20;
        emitter->texture = desc->texture;
        emitter->radius = desc->radius;
        emitter->id = desc->id;
        emitter->time = 0;
        emitter->rate = desc->rate;
        emitter->emitTime = desc->emitTime;
        emitter->restTime = desc->restTime;
        emitter->count = emitter->rate * (desc->life + (desc->lifeRange >> 1));
        emitter->alpha = desc->alpha;
        emitter->startSize = desc->startSize;
        emitter->endAlpha = desc->endAlpha;
        emitter->flags = desc->flags | EMITTER_SHOWN;
        emitter->winds[0] = desc->winds[0];
        emitter->winds[1] = desc->winds[1];
        emitter->winds[2] = desc->winds[2];
        emitter->growTime = desc->growTime;
        emitter->pos.x = desc->pos[0];
        emitter->fadeTime = desc->fadeTime;
        emitter->pos.y = desc->pos[1];
        emitter->frames = desc->frames;
        emitter->pos.z = desc->pos[2];
        emitter->frameTime = desc->frameTime;
        emitter->life = desc->life;
        emitter->lifeRange = desc->lifeRange;
        emitter->size = desc->size;
        emitter->sizeRange = desc->sizeRange;
        emitter->speed = desc->speed;
        emitter->speedRange = desc->speedRange;
        emitter->pitch = TURNS(desc->pitch);
        emitter->pitchRange = TURNS(desc->pitchRange);
        emitter->yaw = TURNS(desc->yaw);
        emitter->yawRange = TURNS(desc->yawRange);
        emitter->particles = ParticleEmitterPiecesAlloc(emitter->count);
        if (emitter->particles == NULL) {
            emitter->count = 0;
        }
        emitter->shadowY = desc->shadowY;
        for (j = 0; j < emitter->count; j++) {
            Particle *particle = &emitter->particles[j];

            particle->flags = 0;
            particle->pos.x = 0.0f;
            particle->pos.y = 0.0f;
            particle->pos.z = 0.0f;
            particle->speed.x = 0.0f;
            particle->speed.y = 0.0f;
            particle->speed.z = 0.0f;
        }
        emitter->parent = NULL;
        if (desc->parentKind != EMITTER_PARENT_NONE) {
            PartTex *parent;

            switch (desc->parentKind) {
            case EMITTER_PARENT_OBJECT:
                model = FldObjGet(desc->target);
                break;
            case EMITTER_PARENT_TENANT:
                model = ChrTenantGetChecked(desc->target)->model;
                break;
            case EMITTER_PARENT_PARTY:
                model = PartyGetMemberById(desc->target)->model;
                break;
            }
            part = ChrModelFindPart(model, desc->part);
            if (part != NULL) {
                parent = PartTexFind(part);
                if (parent == NULL) {
                    parent = PartTexFindFree();
                    parent->part = part;
                    parent->owner = model;
                }
                emitter->parent = parent;
                parent->uses++;
            }
        }
    }
}

/* and its winds */
void ParticleWindLoad(WindDesc *descs, s32 count) {
    s32 i;

    ParticleWindSetCount(count);
    for (i = 0; i < count; i++) {
        ParticleWind *wind = ParticleWindGet(i);
        WindDesc *desc = &descs[i];

        wind->power = desc->power;
        wind->id = desc->id;
        wind->powerSwing = desc->powerSwing;
        wind->flags = desc->flags;
        wind->powerPeriod = desc->powerPeriod;
        wind->kind = desc->kind;
        wind->time = 0;
        wind->pitch = desc->pitch;
        wind->pitchSwing = desc->pitchSwing;
        wind->pitchPeriod = desc->pitchPeriod;
        wind->yaw = desc->yaw;
        wind->yawSwing = desc->yawSwing;
        wind->yawPeriod = desc->yawPeriod;
    }
}
