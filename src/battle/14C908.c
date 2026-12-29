#include "common.h"
#include "btl_actor.h"
#include "slots.h"

#define DISTANCE(a, b) ((*(f32(**)(ActorVec *, ActorVec *))njDistanceP2PSlot)(&(a)->position, &(b)->position))

extern Actor btlUnits[];
extern Actor btlEnemyUnits[]; /* btlUnits + 4: the enemies */

/* Turns every unit still in the fight to its nearest opponent. */
void BtlUnitsFaceNearest(void) {
    Actor *enemy;
    Actor *member;
    Actor *other;
    f32 best;
    s32 i;
    s32 j;

    for (i = 4, enemy = btlEnemyUnits; i < 12; i++, enemy++) {
        if (enemy->life >= 0x40) {
            best = 99999.9f;
            for (other = btlUnits, j = 0; j < 4; j++, other++) {
                if (other->life >= 0x40 && DISTANCE(other, enemy) < best) {
                    best = DISTANCE(other, enemy);
                    enemy->target = j;
                }
            }
            other = &btlUnits[enemy->target];
            enemy->angle = ANGLE(other->position.x - enemy->position.x, other->position.z - enemy->position.z);
        }
    }
    for (i = 0, member = btlUnits; i < 4; i++, member++) {
        if (member->life >= 0x40) {
            best = 99999.9f;
            for (other = btlEnemyUnits, j = 4; j < 12; j++, other++) {
                if (other->life >= 0x40 && DISTANCE(member, other) < best) {
                    best = DISTANCE(member, other);
                    member->target = j;
                }
            }
            other = &btlEnemyUnits[member->target - 4];
            member->angle = ANGLE(other->position.x - member->position.x, other->position.z - member->position.z);
        }
    }
}
