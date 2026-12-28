/* Parked: score 290. Loads a special battle's textures and gives each enemy its tables; the store order around the texture calls differs. */
#include "common.h"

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

extern s32 *D_00161878;
extern Tutorial *D_00170900;
extern s32 ArchiveRead(s32, s32, void *);
extern Actor D_00162468[];
extern Enemy D_00163A88[8];
extern u8 *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *func_0010F410(s32);
extern void func_0014BF38(void *, s32);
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

    D_00170900 = 0;
    if (gSpecialBattle >= 0x65) {
        (*(void (**)(s32))0x101980)(0);
        tutorial = func_0010F410(0xE8);
        D_00170900 = tutorial;
        if (ArchiveRead(2, 0xF, D_00161878) != 0) {
            tutorial->script = PackEntryCopy(D_00161878, gSpecialBattle - 0x65);
            pixels = (*(s32 *(**)(s32))0x1017A8)(0x8000);
            *pixels = 0;
            (*(void (**)(void *, void *, s32, s32, s32))0x100A18)(&images[0], pixels, 0x8902, 0x200, 0x20);
//{
            tutorial->count = 5;
            tutorial->list = tutorial->textures;
            (*(s32 (**)(void *, void *, s32, s32))0x100A20)(tutorial->list, &images[0], 0xF6, 0x40800000);
//|
            tutorial->count = 5;
            (*(s32 (**)(void *, void *, s32, s32))0x100A20)(tutorial->list = tutorial->textures, &images[0], 0xF6, 0x40800000);
//|
            tutorial->list = tutorial->textures;
            tutorial->count = 5;
            (*(s32 (**)(void *, void *, s32, s32))0x100A20)(tutorial->list, &images[0], 0xF6, 0x40800000);
//|
            (*(s32 (**)(void *, void *, s32, s32))0x100A20)((tutorial->count = 5, tutorial->list = tutorial->textures), &images[0], 0xF6, 0x40800000);
//}
            (*(void (**)(void *, void *, s32, s32))0x100A20)(&tutorial->textures[1], &images[0], 0xF7, 0x40800000);
            (*(void (**)(void *, void *, s32, s32))0x100A20)(&tutorial->textures[2], &images[0], 0xF8, 0x40800000);
            (*(void (**)(void *, void *, s32, s32, s32))0x100A18)(&images[1], PackEntry(D_00161878, 5), 0, 0, 0);
            flags = (*(u32 *(**)(void *, s32 *, s32))0x100778)(&header1, &magic1, images[1].name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            (*(void (**)(void *, void *, s32, s32))0x100A20)(&tutorial->textures[3], &images[1], 0, 0x40000000);
            (*(void (**)(void *, void *, s32, s32, s32))0x100A18)(&images[2], PackEntry(D_00161878, 6), 0, 0, 0);
            flags = (*(u32 *(**)(void *, s32 *, s32))0x100778)(&header2, &magic2, images[1].name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            (*(void (**)(void *, void *, s32, s32))0x100A20)(&tutorial->textures[4], &images[2], 0, 0x40000000);
            (*(s32 (**)(void *))0x10077C)(&tutorial->list);
            (*(void (**)(void *))0x101798)(pixels);
            enemy = D_00163A88;
            for (i = 0; i < 8; i++, enemy++) {
                if (enemy->kind != 0) {
                    enemy->unk64 = *(Block78 *)PackEntry(D_00161878, 0xF - (gSpecialBattle - 0x65) * 2);
                    {
                        Block3C *source = (Block3C *)PackEntry(D_00161878, 0x10 - (gSpecialBattle - 0x65) * 2);

                        enemy->unkDC = source[0];
                        enemy->unk118 = source[1];
                        enemy->unk154 = source[2];
                        enemy->unk190 = source[3];
                        enemy->unk1CC = source[4];
                    }
                }
            }
            actor = D_00162468;
            for (j = 7; j >= 0; j--, actor++) {
                if (actor->unk48 > 0) {
                    func_0014BF38(actor, actor->unk120);
                }
            }
//{
            tutorial->unk0 = 0;
            tutorial->unk24 = 0;
            tutorial->unk34 = 0;
            tutorial->unkA8 = tutorial->unkD8 = 0;
//|
            tutorial->unk34 = 0;
            tutorial->unk0 = 0;
            tutorial->unk24 = 0;
            tutorial->unkA8 = tutorial->unkD8 = 0;
//|
            tutorial->unk34 = 0;
            tutorial->unk0 = 0;
            tutorial->unk24 = 0;
            tutorial->unkA8 = 0;
            tutorial->unkD8 = 0;
//}
        }
    }
}
