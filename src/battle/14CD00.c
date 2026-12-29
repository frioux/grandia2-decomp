#include "common.h"
#include "slots.h"

#undef memFreeFn
#define memFreeFn ((void (*)(void *)) * (s32 *)memFreeSlot)
#undef njLoadPvrHeaderFn
#define njLoadPvrHeaderFn ((u32 * (*)(void *, s32 *, s32)) * (s32 *)njLoadPvrHeaderSlot)

typedef struct {
    s32 name;
    u8 unk4[0x28];
} Image;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Header;

typedef struct {
    u8 data[0xC];
} Texture;

typedef struct {
    s32 unk0;
    u8 unk4[0x14];
    void *script;
    u8 unk1C[8];
    s32 unk24;
    u8 unk28[0xC];
    s32 unk34;
    Texture textures[5];
    Texture *list;
    s32 count;
    u8 unk7C[0x2C];
    s32 unkA8;
    u8 unkAC[0x2C];
    s32 unkD8;
} Tutorial;

typedef struct {
    u8 data[0x78];
} Block78;

typedef struct {
    u8 data[0x3C];
} Block3C;

typedef struct {
    s32 kind;
    u8 unk4[0x60];
    Block78 unk64;
    Block3C unkDC;
    Block3C unk118;
    Block3C unk154;
    Block3C unk190;
    Block3C unk1CC;
} Enemy;

typedef struct {
    u8 unk0[0x48];
    s32 unk48;
    u8 unk4C[0xD4];
    s32 unk120;
    u8 unk124[0x130];
} Actor;

extern s32 *btlWorkBuffer;
extern Tutorial *gTutorial;
extern s32 ArchiveRead(s32, s32, void *);
extern Actor btlEnemyUnits[];
extern Enemy btlEnemies[8];
extern u8 *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BattleAlloc(s32);
extern void ActorLoadEnemyStats(void *, s32);
extern s32 gSpecialBattle;

void TutorialLoad(void) {
    Image images[3];
    Header header1;
    Header header2;
    s32 magic1;
    s32 magic2;
    Tutorial *tutorial;
    s32 *pixels;
    u32 *flags;
    Enemy *enemy;
    Actor *actor;
    s32 i;
    s32 j;

    gTutorial = 0;
    if (gSpecialBattle >= 0x65) {
        ((void (*)(s32)) * (s32 *)func_0029BA28_2Slot)(0);
        tutorial = BattleAlloc(0xE8);
        gTutorial = tutorial;
        if (ArchiveRead(2, 0xF, btlWorkBuffer) != 0) {
            tutorial->script = PackEntryCopy(btlWorkBuffer, gSpecialBattle - 0x65);
            pixels = ((s32 * (*)(s32)) * (s32 *)memAllocSlot)(0x8000);
            *pixels = 0;
            ((void (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                &images[0], pixels, 0x8902, 0x200, 0x20);
            tutorial->count = 5;
            tutorial->list = tutorial->textures;
            ((s32 (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                tutorial->list, &images[0], 0xF6, 0x40800000);
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->textures[1], &images[0], 0xF7, 0x40800000);
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->textures[2], &images[0], 0xF8, 0x40800000);
            ((void (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                &images[1], PackEntry(btlWorkBuffer, 5), 0, 0, 0);
            flags = njLoadPvrHeaderFn(&header1, &magic1, images[1].name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->textures[3], &images[1], 0, 0x40000000);
            ((void (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                &images[2], PackEntry(btlWorkBuffer, 6), 0, 0, 0);
            flags = njLoadPvrHeaderFn(&header2, &magic2, images[1].name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->textures[4], &images[2], 0, 0x40000000);
            ((s32 (*)(void *)) * (s32 *)njLoadTextureSlot)(&tutorial->list);
            memFreeFn(pixels);
            enemy = btlEnemies;
            for (i = 0; i < 8; i++, enemy++) {
                if (enemy->kind != 0) {
                    enemy->unk64 = *(Block78 *)PackEntry(btlWorkBuffer, 0xF - (gSpecialBattle - 0x65) * 2);
                    {
                        Block3C *source = (Block3C *)PackEntry(btlWorkBuffer, 0x10 - (gSpecialBattle - 0x65) * 2);

                        enemy->unkDC = source[0];
                        enemy->unk118 = source[1];
                        enemy->unk154 = source[2];
                        enemy->unk190 = source[3];
                        enemy->unk1CC = source[4];
                    }
                }
            }
            actor = btlEnemyUnits;
            for (j = 7; j >= 0; j--, actor++) {
                if (actor->unk48 > 0) {
                    ActorLoadEnemyStats(actor, actor->unk120);
                }
            }
            tutorial->unk0 = 0;
            tutorial->unk24 = 0;
            tutorial->unkA8 = 0;
            tutorial->unkD8 = 0;
            tutorial->unk34 = 0;
        }
    }
}
