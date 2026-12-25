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

extern Party D_00163708[4];
extern Enemy D_00163A88[8];
extern void *D_00161AB8;
extern void *D_00161AC0;
extern void *D_00161AC8;
extern void *D_00161AD0;
extern void func_0010D5D8(void *a, void *b, void *c);
extern void func_00146D88(void *model);

void func_00146DE8(void) {
    Party *member = D_00163708;
    Enemy *enemy;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++, member++) {
        if (member->character != 0) {
            mReleaseTexture(member->texture);
            func_0010D5D8(&member->model, member->unk30, member->unk28);
            if (member->unk2C != 0 && member->character != 3) {
                func_0010D5D8(&member->model, member->unk34, member->unk2C);
            }
            if (member->model != 0) {
                func_00146D88(member->model);
            }
        }
    }
    enemy = D_00163A88;
    for (j = 0; j < 8; j++, enemy++) {
        if (enemy->kind != 0) {
            if (enemy->model != 0) {
                func_00146D88(enemy->model);
            }
            if (enemy->cleanup != 0) {
                enemy->cleanup(enemy);
            }
        }
    }
    mReleaseTexture(&D_00161AB8);
    mReleaseTexture(&D_00161AC0);
    mReleaseTexture(&D_00161AC8);
    mReleaseTexture(D_00161AD0);
}
