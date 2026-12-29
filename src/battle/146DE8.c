#include "common.h"
#include "battle.h"

typedef struct {
    s32 character;
    u8 unk4[4];
    void *model;
    u8 unkC[0x1C];
    void *unk28;
    void *unk2C;
    u8 unk30[4];
    u8 unk34[0xA8];
    void *texture;
} Party;

typedef struct {
    s32 kind;
    u8 unk4[4];
    void *model;
    u8 unkC[0x14];
    void (*cleanup)(void *);
    u8 unk24[0x1E4];
} Enemy;

extern Party btlParty[4];
extern Enemy btlEnemies[8];
extern void *btlFlareTexList;
extern void *btlFxTexList;
extern void *btlShadowTexList;
extern void *btlMenuTexList;
extern void ModelSwapNode(void *a, void *b, void *c);
extern void ModelTreeShowAll(void *model);

void BtlModelsRelease(void) {
    Party *member = btlParty;
    Enemy *enemy;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++, member++) {
        if (member->character != 0) {
            mReleaseTexture(member->texture);
            ModelSwapNode(&member->model, member->unk30, member->unk28);
            if (member->unk2C != 0 && member->character != 3) {
                ModelSwapNode(&member->model, member->unk34, member->unk2C);
            }
            if (member->model != 0) {
                ModelTreeShowAll(member->model);
            }
        }
    }
    enemy = btlEnemies;
    for (j = 0; j < 8; j++, enemy++) {
        if (enemy->kind != 0) {
            if (enemy->model != 0) {
                ModelTreeShowAll(enemy->model);
            }
            if (enemy->cleanup != 0) {
                enemy->cleanup(enemy);
            }
        }
    }
    mReleaseTexture(&btlFlareTexList);
    mReleaseTexture(&btlFxTexList);
    mReleaseTexture(&btlShadowTexList);
    mReleaseTexture(btlMenuTexList);
}
