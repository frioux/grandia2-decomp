#include "common.h"
#include "slots.h"
#pragma oldas

typedef struct {
    f32 x, y, z;
} Vec00131F40;

typedef struct {
    Vec00131F40 position;       /* +0x0 */
    Vec00131F40 velocity;       /* +0xC */
    s32 angle_x;                /* +0x18 */
    s32 angle_y;                /* +0x1C */
    s32 angle_z;                /* +0x20 */
    s32 spin;                   /* +0x24 */
    s32 unk28;
} Particle00131F40;

typedef struct {
    s32 kind;                   /* +0x0 */
    s32 unk4;
    s32 unk8;
    f32 scale;                  /* +0xC */
    f32 unk10;
    Vec00131F40 position;       /* +0x14 */
    Particle00131F40 *particles; /* +0x20 */
} Effect00131F40;

typedef struct {
    s32 count;
    s32 item;
} Found00131F40;

typedef struct {
    u8 pad0[0x10];
    Found00131F40 items[8];     /* +0x10 */
} Spoils00131F40;

extern void *BattleAlloc(s32);
extern Spoils00131F40 btlReward;
extern s32 btlDropPurses[];
extern s32 btlDropPurseCount;
extern Effect00131F40 *btlDropObjs[];
extern u8 *gItems;
#define Rand() ((s32 (*)(void)) *(s32 *) syRandSlot)()
#define RandF() ((f32) Rand() * 0.000030517578f)

void BtlEnemyDrop(s32 type, Vec00131F40 *position) {
    Effect00131F40 *effect;
    Particle00131F40 *particle;
    s32 i;
    s32 j;
    s32 k;

    if (type == 3) {
        return;
    }
    {
        Effect00131F40 **slot = btlDropObjs;
        for (i = 0; i < 8; i++, slot++) {
            if (*slot == NULL) {
                break;
            }
        }
    }
    if (i < 8) {
        effect = BattleAlloc(0x24);
        effect->unk4 = 0;
        btlDropObjs[i] = effect;
        effect->scale = 1.0f;
        effect->unk8 = 0;
        effect->position = *position;
        effect->particles = NULL;
        if (type < 3) {
            if (btlDropPurseCount < 8) {
                btlDropPurses[btlDropPurseCount++] = type + 1;
            }
            effect->kind = type;
            if (type == 0) {
                Particle00131F40 *one;
                one = BattleAlloc(0x2C);
                effect->particles = one;
                one->position = *position;
                one->velocity.x = 0.0f;
                one->velocity.z = 0.0f;
                one->position.y = 100.0f;
                one->velocity.y = 10.0f;
                one->angle_x = RandF() * 65536.0f;
                one->angle_z = RandF() * 65536.0f;
                one->angle_y = 8192.0f - RandF() * 16384.0f;
                one->spin = 8192.0f - RandF() * 16384.0f;
                one->unk28 = 0;
            } else {
                particle = effect->particles = BattleAlloc(0x210);
                for (j = 0; j < 12; j++, particle++) {
                    particle->position = *position;
                    particle->position.y = 100.0f;
                    particle->velocity.x = (RandF() - 0.5f) * 4.0f;
                    particle->velocity.y = RandF() * 10.0f;
                    particle->velocity.z = (RandF() - 0.5f) * 4.0f;
                    particle->angle_x = RandF() * 65536.0f;
                    particle->angle_z = RandF() * 65536.0f;
                    particle->angle_y = 8192.0f - RandF() * 16384.0f;
                    particle->spin = 8192.0f - RandF() * 16384.0f;
                    particle->unk28 = 0;
                }
            }
        } else {
            effect->kind = *(s8 *) (gItems + type * 0x50 + 0x3C);
            effect->unk10 = 10.0f;
            effect->position.y = 100.0f;
            for (k = 0; k < 8; k++) {
                if (btlReward.items[k].count > 0 && btlReward.items[k].item == type) {
                    btlReward.items[k].count++;
                    return;
                }
            }
            for (k = 0; k < 7; k++) {
                if (btlReward.items[k].count == 0) {
                    break;
                }
            }
            btlReward.items[k].count = 1;
            btlReward.items[k].item = type;
        }
    }
}
