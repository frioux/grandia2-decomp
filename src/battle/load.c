/* Loading a battle: the archives, the models and motions of both sides, and letting them go. */
#include "common.h"
#include "btl_files.h"
#include "slots.h"
#include "battle.h"
#include "btl_actor.h"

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
    void *data;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
} Font;

typedef struct {
    u8 unk0[0x1D8];
    u8 *unk1D8;
    u8 unk1DC[0x8];
    u8 *unk1E4;
    u8 *unk1E8;
    u8 *unk1EC;
    struct Item *unk1F0;
    u8 *unk1F4;
    u8 *unk1F8;
    u8 *unk1FC;
    u8 *unk200;
    u8 *unk204;
} Global161804;

typedef struct {
    u8 unk0[0x24];
    s8 moves[0x400];
} Save164F50;

typedef struct {
    u8 unk0[0x3E];
    s8 kind;
    u8 unk3F[0x5];
    u32 unk44;
    u32 unk48;
    u8 unk4C[0x4];
} Item;

typedef struct {
    s32 character;
    u8 unk4[0x8];
    void *module;
    u8 unk10[0x8];
    void (*setup)(void *);
    u8 unk1C[0xC4];
} MemberModule;

typedef struct {
    s32 kind;
    u8 unk4[0xC];
    void *module;
    u8 unk14[0x4];
    void (*setup)(void *);
    u8 unk1C[0x4];
    s32 unk20;
    u8 unk24[0x1E4];
} EnemyModule;

typedef void (*ModuleInit)(void *);

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} TexName;

typedef struct {
    s32 *header;
    u8 unk4[0x28];
} TexInfo;

typedef struct {
    u8 data[0x10];
} PvrHeader;

typedef struct {
    s32 character;
} Member;

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0xD4];
    Member *member;
    u8 unk124[0x130];
} Unit;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} PoseNode;

typedef struct {
    PoseNode *nodes;
    u32 count;
} Pack;

typedef struct {
    s32 id;
    void *pose;
    Pack *main;
} PoseEntry;

typedef struct {
    s32 count;
    PoseEntry entry[1];
} PoseTable;

typedef struct {
    u8 unk0[0x40];
    s16 weapon;
    u8 unk42[0x286];
    s16 secondWeapon;
} ChrRecord;

typedef struct {
    s32 id;
    u8 unk4[0x4];
    void *pose;
    u8 unkC[0x14];
    PoseNode *nodePointer;
    u32 nodeCount;
    void *matrices;
    void *extraMatrices;
    void *buffer;
    void *secondBuffer;
    void *motion;
    u8 unk3C[0x20];
    void *secondMotion;
    u8 unk60[0x10];
    void *texture;
    u8 unk74[0x20];
    void *secondTexture;
    u8 unk98[0x10];
    PoseNode nodes[4];
    Pack *main;
    Pack *extra;
} MemberLoad;

typedef struct {
    s32 character;
    u8 unk4[0x34];
    void *unk38;
    void *unk3C[14];
    void *unk74[13];
} MemberMotionsLoad;

typedef struct {
    u8 bytes[0x78];
} Table;

typedef struct {
    u8 bytes[60];
} Anim;

typedef struct MotionData MotionData;

typedef struct {
    s32 kind;
    u8 unk4[0x4];
    MotionData *image;
    BtlTexList *textures;
    u8 unk10[0x18];
    void *body;
    void *shadow;
    u8 unk30[0xC];
    void *weapon;
    void *extra;
    u8 unk44[0xC];
    void *unk50;
    void *unk54;
    u8 unk58[0xC];
    Table table;
    Anim anims[5];
} EnemyLoad;

typedef struct {
    s32 kind;
    u8 unk4[0x4];
    MotionData *image;
    BtlTexList *textures;
    void *body;
    void *weapon;
    void *shadow;
    void *extra;
} Loaded;

typedef struct {
    u8 unk0[0x34];
    s32 count;
    Loaded loaded[1];
} EnemyHandoff;

typedef struct {
    s32 kind;
    u8 unk4[0x24];
    void *unk28[5];
    void *unk3C[5];
    void *unk50[5];
} EnemyMotionsLoad;

typedef struct Node {
    u32 flags;
    void *model;
    u8 unk8[0x24];
    struct Node *child;
    struct Node *sibling;
} Node;

typedef struct {
    s32 character;
    u8 unk4[0x4];
    void *model;
    u8 unkC[0x1C];
    void *unk28;
    void *unk2C;
    u8 unk30[4];
    u8 unk34[0xA8];
    void *texture;
} MemberRelease;

typedef struct {
    s32 kind;
    u8 unk4[0x4];
    void *model;
    u8 unkC[0x14];
    void (*cleanup)(void *);
    u8 unk24[0x1E4];
} EnemyRelease;

extern s32 btlStartMode;
extern void *btlHandoff;
extern s32 btlAbortStatus;
extern BtlTexList btlFlareTexList;
extern BtlTexList *btlMenuTextures;
extern u8 *btlEggSpells;
extern u8 *btlChrSkills;
extern u8 *btlChrParams;
extern u8 *btlChrRecords;
extern u8 *gLevelTables;
extern u8 *btlSkillLevels;
extern u8 *gSkills;
extern Save164F50 btlSaveStatus;
extern Texture D_170450[];
extern Texture D_1708B0[];
extern BtlTexList D_1708F0;
extern s32 btlArchiveBuffer;
extern s32 btlArchiveCount;
extern s32 btlArchiveBufferUsed;
extern s32 btlLoadUnit;
extern s32 btlPictureStage;
extern s32 btlPictureStep;
extern Item *gItems;
extern u8 *gPartyMoves;
extern s32 gSpecialBattle;
extern u8 btlParty[];
extern u8 btlEnemies[];
extern ModuleInit ModuleEntry(void *);
extern void BtlFormationLoad(void *);
extern void BtlDropItemModelsLoad(void);
extern s16 *btlMoveVoices;
extern BtlTexList btlFxTexList;
extern BtlTexList btlShadowTexList;
extern BtlTexList *btlMenuTexList;
extern TexName D_170658[];
extern TexName D_170788[];
extern TexName D_170848[];
extern BtlTexList D_1708A8;
extern s32 btlPictureIndex;
extern void BtlTargetMenuLoad(s32 *pack);
extern void FxHitLoad(s32 *pack);
extern void UnitEffectAssetsLoad(s32 *pack);
extern void BtlDropModelsLoad(s32 *pack);
extern void SoundLoadPackBank(s32 *pack);
extern void BtlChunkUnpack(u8 **, void *);
extern void ModelTexIdAdd(void *, u32);
extern void ModelSwapNode(void *a, void *b, void *c);
extern s32 btlEnemyAltSet;
extern EnemyModule btlEnemiesByUnit[];
extern void BtlScreenTexRelease(void);

void BtlChrModelLoad(MemberLoad *model);
void EnemyModelLoad(EnemyLoad *fighter);

void BattleLoad(void) {
    if (btlStartMode == 0) {
        btlArchiveBuffer = (s32)BattleAlloc(0xC18);
        btlArchiveCount = 1;
        btlArchiveBufferUsed = 0;
        ArchiveOpen(STR_0016A8E0, 0xA6);
        ArchiveOpen(STR_0016A8E8, 0x12);
        ArchiveOpen(STR_0016A8F0, 0x3C);
        ArchiveOpen(STR_0016A900, 0x70);
        ArchiveOpen(STR_0016A910, 0x1A4);
        ArchiveOpen(STR_0016A920, 0xCF);
        ArchiveOpen(STR_0016A930, 0x80);
        ArchiveOpen(STR_0016A940, 0xA8);
        ArchiveOpen(STR_0016A950, 0x63);
    }
    if (btlStartMode == 0) {
        if ((gPartyMoves = ArchiveRead(2, 7, 0)) == 0 || (btlChrParams = ArchiveRead(2, 8, 0)) == 0 ||
            (gLevelTables = ArchiveRead(2, 0xA, 0)) == 0 || (btlSkillLevels = ArchiveRead(2, 0xC, 0)) == 0 ||
            (gSkills = ArchiveRead(2, 9, 0)) == 0 || (gItems = ArchiveRead(2, 6, 0)) == 0) {
            return;
        }
        if (btlSaveStatus.moves[0] == 1) {
            s8 *move = btlSaveStatus.moves;
            Item *item = gItems;
            s32 k;

            for (k = 0; k < 0x400; k++, move++, item++) {
                if (item->unk44 == 0xFFFFFFFF && item->unk48 == item->unk44) {
                    *move = 0;
                } else {
                    *move = 0xA;
                }
            }
        }
        if (ArchiveRead(2, 0x10, btlWorkBuffer) == 0) {
            return;
        }
        {
            Font font;
            Image images[5];
            Header header;
            s32 magic;
            u32 *flags;

            font.data = PackEntry(btlWorkBuffer, 0) + 0x10;
            font.unk4 = 6;
            font.unk6 = 0;
            font.unk8 = 0;
            font.unkA = 0x100;
            (*(void (**)(s32))njSetPaletteModeSlot)(6);
            ((s32 (*)(s32, s16, void *)) * (s32 *)njSetPaletteDataSlot)(0, font.unkA, font.data);
            {
                Image *image = images;
                Texture *texture = D_1708B0;
                s32 i;

                for (i = 0; i < 5; i++, texture++, image++) {
                    ((s32 (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        image, PackEntry(btlWorkBuffer, i + 1), 0, 0, 0);
                    flags = njLoadPvrHeader(&header, &magic, image->name);
                    if (flags != 0) {
                        flags -= 2;
                        *flags |= 0x8000;
                    }
                    ((s32 (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(texture, image, 0, 0x40000000);
                }
            }
            D_1708F0.names = D_1708B0;
            D_1708F0.count = 5;
            ((s32 (*)(void *)) * (s32 *)njLoadTextureSlot)(&D_1708F0);
            btlMenuTextures = &D_1708F0;
        }
    } else {
        btlChrParams = ((Global161804 *)btlHandoff)->unk1E4;
        btlEggSpells = ((Global161804 *)btlHandoff)->unk1F4;
        gPartyMoves = ((Global161804 *)btlHandoff)->unk1FC;
        btlChrSkills = ((Global161804 *)btlHandoff)->unk200;
        btlChrRecords = ((Global161804 *)btlHandoff)->unk1E8;
        gLevelTables = ((Global161804 *)btlHandoff)->unk1EC;
        btlSkillLevels = ((Global161804 *)btlHandoff)->unk1F8;
        gSkills = ((Global161804 *)btlHandoff)->unk204;
        gItems = ((Global161804 *)btlHandoff)->unk1F0;
        btlMenuTextures = ((Global161804 *)btlHandoff)->unk1D8;
    }
    BtlDropItemModelsLoad();
    if (btlAbortStatus < 0) {
        return;
    }
    {
        MemberModule *member;
        s32 i;

        for (i = 0, member = (MemberModule *)btlParty; i < 4; i++, member++) {
            ModuleInit init;

            if (member->character != 0) {
                member->module = ArchiveRead(1, member->character - 1, 0);
                FlushCache(0);
                FlushCache(0);
                FlushCache(2);
                if (member->module == 0) {
                    return;
                }
                init = ModuleEntry(member->module);
                FlushCache(0);
                FlushCache(2);
                init(member);
                BtlChrModelLoad(member);
                if (btlAbortStatus < 0) {
                    return;
                }
                if (member->setup != 0) {
                    member->setup(member);
                }
                if (btlAbortStatus < 0) {
                    return;
                }
            }
        }
    }
    {
        EnemyModule *enemy;
        s32 i;

        for (i = 0, enemy = (EnemyModule *)btlEnemies; i < 8; i++, enemy++) {
            ModuleInit init;

            if (enemy->kind != 0) {
                switch (enemy->kind) {
                case 0xB:
                case 0x14:
                case 0x1C:
                case 0x3D:
                case 0x46:
                case 0x4E:
                case 0x65:
                case 0x66:
                case 0x68:
                    gSpecialBattle = 0xC;
                    break;
                case 0x1D:
                case 0x1E:
                case 0x4F:
                    gSpecialBattle = 0xB;
                    break;
                case 0x69:
                    gSpecialBattle = 0xA;
                    break;
                default:
                    if (gSpecialBattle == 0xC) {
                        gSpecialBattle = 0xD;
                    }
                    break;
                }
                if (enemy->kind < 0x33) {
                    enemy->module = ArchiveRead(1, enemy->kind + 6, 0);
                } else if (enemy->kind < 0x64) {
                    enemy->module = ArchiveRead(1, enemy->kind - 0xE, 0);
                } else if (enemy->kind < 0x6F) {
                    enemy->module = ArchiveRead(1, enemy->kind + 0x21, 0);
                } else if (enemy->kind < 0x79) {
                    gSpecialBattle = 1;
                    enemy->module = ArchiveRead(1, enemy->kind + 0x1C, 0);
                } else if (enemy->kind < 0x83) {
                    gSpecialBattle = 2;
                    enemy->module = ArchiveRead(1, enemy->kind + 0x16, 0);
                } else if (enemy->kind < 0x8D) {
                    gSpecialBattle = 3;
                    enemy->module = ArchiveRead(1, enemy->kind + 0x10, 0);
                } else if (enemy->kind < 0x97) {
                    gSpecialBattle = 4;
                    enemy->module = ArchiveRead(1, enemy->kind + 9, 0);
                } else if (enemy->kind < 0xA1) {
                    gSpecialBattle = 5;
                    enemy->module = ArchiveRead(1, enemy->kind + 2, 0);
                } else if (enemy->kind < 0xAB) {
                    gSpecialBattle = 6;
                    enemy->module = ArchiveRead(1, enemy->kind - 5, 0);
                } else if (enemy->kind < 0xB5) {
                    gSpecialBattle = 7;
                    enemy->module = ArchiveRead(1, enemy->kind - 0xC, 0);
                } else if (enemy->kind < 0xBF) {
                    gSpecialBattle = 8;
                    enemy->module = ArchiveRead(1, enemy->kind - 0x14, 0);
                } else if (enemy->kind < 0xC9) {
                    gSpecialBattle = 9;
                    enemy->module = ArchiveRead(1, enemy->kind - 0x1A, 0);
                }
                FlushCache(0);
                FlushCache(0);
                FlushCache(2);
                if (enemy->module == 0) {
                    return;
                }
                enemy->unk20 = 0;
                init = ModuleEntry(enemy->module);
                FlushCache(0);
                FlushCache(2);
                init(enemy);
                EnemyModelLoad(enemy);
                if (btlAbortStatus < 0) {
                    return;
                }
                if (enemy->setup != 0) {
                    enemy->setup(enemy);
                }
                if (btlAbortStatus < 0) {
                    return;
                }
            }
        }
    }
    if (ArchiveRead(2, 0, btlWorkBuffer) != 0) {
        Image images[0x2B];
        Header header;
        s32 magic;
        u32 *flags;

        Image *image = images;
        Texture *texture = D_170450;
        s32 i;

        for (i = 0; i < 0x2B; i++, texture++, image++) {
            ((s32 (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                image, PackEntry(btlWorkBuffer, i), 0, 0, 0);
            flags = njLoadPvrHeader(&header, &magic, image->name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            ((s32 (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(texture, image, 0, 0x40000000);
        }
        btlFlareTexList.names = D_170450;
        btlFlareTexList.count = 0x2B;
        ((s32 (*)(void *)) * (s32 *)njLoadTextureSlot)(&btlFlareTexList);
        BtlFormationLoad(btlWorkBuffer);
        btlLoadUnit = 0;
        btlPictureStage = 1;
        btlPictureStep = 1;
    }
}

/* Loads the pictures and tables that every battle uses, a step a call. */
void BtlLoadCommonPictures(void) {
    TexInfo first[25];
    PvrHeader firstPvr;
    BtlTexList firstList;
    TexInfo second[16];
    BtlTexList secondList;
    TexInfo third[8];
    PvrHeader thirdPvr;
    PvrHeader fourthPvr;
    BtlTexList thirdList;

    switch (btlPictureStage) {
    case 1:
        switch (btlPictureStep) {
        case 1:
            if (ArchiveReadAsync(2, 1, btlWorkBuffer)) {
                btlPictureStep++;
            }
            break;
        case 2: {
            s32 data;
            u32 *flags;
            TexInfo *info = first;
            TexName *name = D_170658;
            s32 i;

            for (i = 0; i < 25; i++, name++, info++) {
                ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                    info, PackEntry(btlWorkBuffer, i + 40), 0, 0, 0);
                flags = njLoadPvrHeader(&firstPvr, &data, info->header);
                if (flags != 0) {
                    flags -= 2;
                    *flags |= 0x8000;
                }
                ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, info, 0, 0x40000000);
            }
        }
            btlFxTexList.names = D_170658;
            btlFxTexList.count = 25;
            btlPictureStep++;
            btlPictureIndex = 0;
            break;
        case 3:
            if (btlPictureIndex < 25) {
                firstList.count = 1;
                firstList.names = &D_170658[btlPictureIndex];
                ((s32 (*)(BtlTexList *)) * (s32 *)njLoadTextureSlot)(&firstList);
                btlPictureIndex++;
            } else {
                btlPictureStep = 1;
                btlPictureStage++;
            }
            break;
        }
        break;
    case 2:
        switch (btlPictureStep) {
        case 1: {
            s32 data;
            u32 *flags;
            TexInfo *info = second;
            TexName *name = D_170788;
            s32 i;

            for (i = 0; i < 16; i++, name++, info++) {
                ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                    info, PackEntry(btlWorkBuffer, 39), 0, 0, 0);
                flags = njLoadPvrHeader(&firstList, &data, info->header);
                if (flags != 0) {
                    flags -= 2;
                    *flags |= 0x8000;
                }
                ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, info, 0, 0x40000000);
            }
        }
            btlShadowTexList.names = D_170788;
            btlShadowTexList.count = 16;
            btlPictureStep++;
            btlPictureIndex = 0;
            break;
        case 2:
            if (btlPictureIndex < 16) {
                secondList.count = 1;
                secondList.names = &D_170788[btlPictureIndex];
                ((s32 (*)(BtlTexList *)) * (s32 *)njLoadTextureSlot)(&secondList);
                btlPictureIndex++;
            } else {
                btlPictureStep = 3;
            }
            break;
        case 3: {
            TexInfo *info = third;
            TexName *name = D_170848;
            Unit *unit;
            s32 i;

            {
                s32 data;
                u32 *flags;

                for (i = 0, unit = btlUnits; i < 4; name++, info++, i++, unit++) {
                    s32 n = unit->state != 0 ? unit->member->character - 1 : 0;

                    ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlWorkBuffer, n + 32), 0, 0, 0);
                    flags = njLoadPvrHeader(&thirdPvr, &data, info->header);
                    if (flags != 0) {
                        flags -= 2;
                        *flags |= 0x8000;
                    }
                    ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
            }
            {
                s32 data;
                u32 *flags;

                for (i = 0, unit = btlUnits; i < 4; name++, info++, i++, unit++) {
                    s32 n = unit->state != 0 ? unit->member->character - 1 : 0;

                    ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlWorkBuffer, n + 25), 0, 0, 0);
                    flags = njLoadPvrHeader(&fourthPvr, &data, info->header);
                    if (flags != 0) {
                        flags -= 2;
                        *flags |= 0x8000;
                    }
                    ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
            }
        }
            D_1708A8.names = D_170848;
            D_1708A8.count = 8;
            btlPictureStep++;
            btlPictureIndex = 0;
            break;
        case 4:
            if (btlPictureIndex < 8) {
                thirdList.count = 1;
                thirdList.names = &D_170848[btlPictureIndex];
                ((s32 (*)(BtlTexList *)) * (s32 *)njLoadTextureSlot)(&thirdList);
                btlPictureIndex++;
            } else {
                btlMenuTexList = &D_1708A8;
                btlPictureStep = 1;
                btlPictureStage++;
            }
            break;
        }
        break;
    case 3:
        BtlTargetMenuLoad(btlWorkBuffer);
        btlPictureStage++;
        break;
    case 4:
        FxHitLoad(btlWorkBuffer);
        btlPictureStage++;
        break;
    case 5:
        UnitEffectAssetsLoad(btlWorkBuffer);
        btlPictureStage++;
        break;
    case 6:
        BtlDropModelsLoad(btlWorkBuffer);
        btlPictureStage++;
        break;
    case 7:
        btlMoveVoices = PackEntryCopy(btlWorkBuffer, 9);
        btlPictureStage++;
        break;
    case 8:
        SoundLoadPackBank(btlWorkBuffer);
        btlPictureStage++;
        break;
    case 9:
        if (((s32 (*)(void)) * (s32 *)sdLoading_2Slot)() == 0) {
            btlPictureStage = 0;
        }
        break;
    }
}

void BtlChrModelLoad(MemberLoad *model) {
    u8 *stream;
    u8 *second;
    u8 *third;
    PoseNode *node;
    u32 i;
    if (btlStartMode == 0) {
        if (ArchiveRead(9, model->id - 1, btlWorkBuffer) == 0) {
            return;
        }
        stream = PackEntry(btlWorkBuffer, 0);
        model->main = BtlChunkUnpackAlloc(&stream);
        model->pose = BtlChunkUnpackAlloc(&stream);
        BtlTexListLoadPack(btlWorkBuffer, model->main);
    } else {
        PoseEntry *entry = ((PoseTable *)btlHandoff)->entry;
        s32 j;
        for (j = 0; j < ((PoseTable *)btlHandoff)->count; j++, entry++) {
            if (entry->id == model->id) {
                break;
            }
        }
        model->main = entry->main;
        model->pose = entry->pose;
    }
    if (ArchiveRead(4, (model->id - 1) * 16, btlWorkBuffer) == 0) {
        return;
    }
    second = PackEntry(btlWorkBuffer, 0);
    model->motion = BtlChunkUnpackAlloc(&second);
    model->texture = PackEntryCopy(btlWorkBuffer, 1);
    second = PackEntry(btlWorkBuffer, 2);
    model->secondMotion = BtlChunkUnpackAlloc(&second);
    model->secondTexture = PackEntryCopy(btlWorkBuffer, 3);
    if (model->id == 1) {
        if (btlStartMode == 0) {
            if (ArchiveRead(4, 5, btlWorkBuffer) == 0) {
                return;
            }
        } else {
            switch (gItems[((ChrRecord *)btlChrRecords)->weapon].kind) {
                case 1:
                    if (ArchiveRead(4, 7, btlWorkBuffer) == 0) {
                    return;
                }
                    break;
                case 0xE:
                    if (ArchiveRead(4, 6, btlWorkBuffer) == 0) {
                    return;
                }
                    break;
                default:
                    if (ArchiveRead(4, 5, btlWorkBuffer) == 0) {
                    return;
                }
                    break;
            }
        }
        third = PackEntry(btlWorkBuffer, 0);
        model->extra = BtlChunkUnpackAlloc(&third);
        model->buffer = BattleAlloc(0x2800);
        BtlChunkUnpack(&third, model->buffer);
    } else
        if (model->id == 7) {
        if ((btlStartMode != 0) && (gItems[((ChrRecord *)btlChrRecords)->secondWeapon].kind == 0x12)) {
            if (ArchiveRead(4, 0x65, btlWorkBuffer) == 0) {
                return;
            }
        } else {
            if (ArchiveRead(4, 0x66, btlWorkBuffer) == 0) {
                return;
            }
        }
        third = PackEntry(btlWorkBuffer, 0);
        model->extra = BtlChunkUnpackAlloc(&third);
        model->buffer = BattleAlloc(0xC00);
        BtlChunkUnpack(&third, model->buffer);
    } else {
        third = PackEntry(btlWorkBuffer, 4);
        model->extra = BtlChunkUnpackAlloc(&third);
        {
            u8 *saved = third;

            model->buffer = BtlChunkUnpackAlloc(&third);
            if (model->extraMatrices != 0) {
                if (model->id == 3) {
                    u32 *part;

                    third = PackEntry(btlWorkBuffer, 5);
                    part = BtlChunkUnpackAlloc(&third);
                    model->secondBuffer = part;
                    *part &= 0xFFFFFFF8;
                } else {
                    third = saved;
                    model->secondBuffer = BtlChunkUnpackAlloc(&third);
                }
            }
        }
    }
    BtlTexListLoadPack(btlWorkBuffer, model->extra);
    node = model->nodePointer = model->nodes;
    for (i = 0; i < model->main->count; i++) {
        *(node++) = model->main->nodes[i];
    }
    for (i = 0; i < model->extra->count; i++) {
        *(node++) = model->extra->nodes[i];
    }
    model->nodeCount = model->main->count + model->extra->count;
    ModelTexIdAdd(model->buffer, model->main->count);
    ModelSwapNode(&model->pose, &model->buffer, model->matrices);
    if (model->extraMatrices != 0) {
        ModelTexIdAdd(model->secondBuffer, model->main->count);
        if (model->id != 3) {
            ModelSwapNode(&model->pose, &model->secondBuffer, model->extraMatrices);
        }
    }
}

s32 BtlChrMotionsLoadAsync(MemberMotionsLoad *member) {
    u8 *stream;
    s32 i;

    if (ArchiveReadAsync(4, (member->character - 1) * 16 | 1, btlWorkBuffer) != 0) {
        for (i = 1; i < 14; i++) {
            stream = PackEntry(btlWorkBuffer, i);
            if (stream != (u8 *)btlWorkBuffer) {
                member->unk3C[i - 1] = BtlChunkUnpackAlloc(&stream);
            } else if (i != 9) {
                member->unk3C[i - 1] = member->unk38;
            }
        }
        for (i = 15; i < 28; i++) {
            if (i != 23) {
                member->unk74[i - 15] = PackEntryCopy(btlWorkBuffer, i);
            }
        }
        return 1;
    }
    return 0;
}

void EnemyModelLoad(EnemyLoad *fighter) {
    u8 *cursor;
    u8 *image;
    Anim *anims;
    Loaded *loaded;
    s32 n;

    if (fighter->kind < 100) {
        if (!ArchiveRead(5, (fighter->kind < 51 ? fighter->kind - 1 : fighter->kind - 21) * 5, btlWorkBuffer)) {
            return;
        }
    } else if (fighter->kind < 111) {
        if (!ArchiveRead(5, fighter->kind * 8 - 508, btlWorkBuffer)) {
            return;
        }
    } else {
        if (!ArchiveRead(6, (fighter->kind - 111) * 2, btlWorkBuffer)) {
            return;
        }
    }
    fighter->unk50 = PackEntryCopy(btlWorkBuffer, 2);
    fighter->unk54 = PackEntryCopy(btlWorkBuffer, 5);
    fighter->table = *(Table *)PackEntry(btlWorkBuffer, !btlEnemyAltSet ? 6 : 8);
    anims = (Anim *)PackEntry(btlWorkBuffer, !btlEnemyAltSet ? 7 : 9);
    fighter->anims[0] = anims[0];
    fighter->anims[1] = anims[1];
    fighter->anims[2] = anims[2];
    fighter->anims[3] = anims[3];
    fighter->anims[4] = anims[4];
    if (btlStartMode == 0) {
        if (fighter->kind < 100) {
            if (!ArchiveRead(5, fighter->kind + 339, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 111) {
            if (!ArchiveRead(5, fighter->kind + 279, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 121) {
            if (!ArchiveRead(6, fighter->kind + 69, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 131) {
            if (!ArchiveRead(6, fighter->kind + 63, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 141) {
            if (!ArchiveRead(6, fighter->kind + 57, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 151) {
            if (!ArchiveRead(6, fighter->kind + 50, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 161) {
            if (!ArchiveRead(6, fighter->kind + 43, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 171) {
            if (!ArchiveRead(6, fighter->kind + 36, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 181) {
            if (!ArchiveRead(6, fighter->kind + 29, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 191) {
            if (!ArchiveRead(6, fighter->kind + 21, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 201) {
            if (!ArchiveRead(6, fighter->kind + 15, btlWorkBuffer)) {
                return;
            }
        }
        cursor = PackEntry(btlWorkBuffer, 0);
        if (cursor != btlWorkBuffer) {
            fighter->body = BtlChunkUnpackAlloc(&cursor);
        } else {
            fighter->body = 0;
        }
        cursor = PackEntry(btlWorkBuffer, 1);
        if (cursor != btlWorkBuffer) {
            fighter->weapon = BtlChunkUnpackAlloc(&cursor);
        } else {
            fighter->weapon = 0;
        }
        cursor = PackEntry(btlWorkBuffer, 2);
        if (cursor != btlWorkBuffer) {
            fighter->shadow = BtlChunkUnpackAlloc(&cursor);
        } else {
            fighter->shadow = fighter->body;
        }
        cursor = PackEntry(btlWorkBuffer, 3);
        if (cursor != btlWorkBuffer) {
            fighter->extra = BtlChunkUnpackAlloc(&cursor);
        } else {
            fighter->extra = 0;
        }
        if (fighter->kind < 51) {
            if (!ArchiveRead(9, fighter->kind + 6, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 100) {
            if (!ArchiveRead(9, fighter->kind - 14, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 111) {
            if (!ArchiveRead(9, fighter->kind - 34, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 121) {
            if (!ArchiveRead(9, fighter->kind - 39, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 131) {
            if (!ArchiveRead(9, fighter->kind - 45, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 141) {
            if (!ArchiveRead(9, fighter->kind - 51, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 151) {
            if (!ArchiveRead(9, fighter->kind - 58, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 161) {
            if (!ArchiveRead(9, fighter->kind - 65, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 171) {
            if (!ArchiveRead(9, fighter->kind - 72, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 181) {
            if (!ArchiveRead(9, fighter->kind - 79, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 191) {
            if (!ArchiveRead(9, fighter->kind - 87, btlWorkBuffer)) {
                return;
            }
        } else if (fighter->kind < 201) {
            if (!ArchiveRead(9, fighter->kind - 93, btlWorkBuffer)) {
                return;
            }
        }
        image = PackEntry(btlWorkBuffer, 0);
        if (image[2] == 'T') {
            fighter->textures = BtlChunkUnpackAlloc(&image);
        } else {
            fighter->textures = 0;
        }
        fighter->image = BtlChunkUnpackAlloc(&image);
        if (fighter->textures != 0) {
            BtlTexListLoadPack(btlWorkBuffer, fighter->textures);
        }
    } else {
        n = ((EnemyHandoff *)btlHandoff)->count;
        for (loaded = ((EnemyHandoff *)btlHandoff)->loaded; n > 0; n--, loaded++) {
            if (loaded->kind == fighter->kind) {
                break;
            }
        }
        fighter->body = loaded->body;
        fighter->textures = loaded->textures;
        fighter->image = loaded->image;
        fighter->weapon = loaded->weapon;
        if (loaded->shadow != 0) {
            fighter->shadow = loaded->shadow;
        } else {
            fighter->shadow = fighter->body;
        }
        fighter->extra = loaded->extra;
    }
}

s32 BtlEnemyMotionsLoadAsync(EnemyMotionsLoad *enemy) {
    u8 *stream;
    s32 archive;
    s32 entry;
    s32 i;

    if (enemy->kind < 100) {
        if (enemy->kind < 0x33) {
            archive = 5;
            entry = (enemy->kind - 1) * 5 + 1;
        } else {
            archive = 5;
            entry = (enemy->kind - 0x15) * 5 + 1;
        }
    } else if (enemy->kind < 0x6F) {
        archive = 5;
        entry = enemy->kind * 8 - 0x1FB;
    } else {
        archive = 6;
        entry = (enemy->kind - 0x6F) * 2 + 1;
    }
    if (ArchiveReadAsync(archive, entry, btlWorkBuffer) != 0) {
        i = 2;
        if ((u32)(enemy->kind - 0x6F) <= 3) {
            i = 1;
        }
        for (; i < 5; i++) {
            stream = PackEntry(btlWorkBuffer, i);
            if (stream != (u8 *)btlWorkBuffer) {
                enemy->unk28[i] = BtlChunkUnpackAlloc(&stream);
            } else {
                enemy->unk28[i] = enemy->unk28[0];
            }
            stream = PackEntry(btlWorkBuffer, i + 5);
            if (stream != (u8 *)btlWorkBuffer) {
                enemy->unk3C[i] = BtlChunkUnpackAlloc(&stream);
            } else {
                enemy->unk3C[i] = 0;
            }
            enemy->unk50[i] = PackEntryCopy(btlWorkBuffer, i + 10);
        }
        return 1;
    }
    return 0;
}

s32 BtlLoadAsyncStep(void) {
    if (btlLoadUnit < 4) {
        if (((MemberModule *)btlParty)[btlLoadUnit].character != 0) {
            if (BtlChrMotionsLoadAsync(&((MemberModule *)btlParty)[btlLoadUnit]) != 0) {
                btlLoadUnit++;
            }
        } else {
            btlLoadUnit++;
        }
    } else if (btlLoadUnit < 12) {
        if (btlEnemiesByUnit[btlLoadUnit].kind != 0) {
            if (BtlEnemyMotionsLoadAsync(&btlEnemiesByUnit[btlLoadUnit]) != 0) {
                btlLoadUnit++;
            }
        } else {
            btlLoadUnit++;
        }
    } else if (btlLoadUnit == 12) {
        BtlLoadCommonPictures();
        if (btlPictureStage == 0) {
            btlLoadUnit++;
            memFree(btlWorkBuffer);
            btlWorkBuffer = 0;
            BtlScreenTexRelease();
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}

void ModelTreeShowAll(Node *node) {
    if (node->model != 0) {
        node->flags &= ~8;
    }
    if (node->child != 0) {
        ModelTreeShowAll(node->child);
    }
    if (node->sibling != 0) {
        ModelTreeShowAll(node->sibling);
    }
}

void BtlModelsRelease(void) {
    MemberRelease *member = (MemberRelease *)btlParty;
    EnemyRelease *enemy;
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
    enemy = (EnemyRelease *)btlEnemies;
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
