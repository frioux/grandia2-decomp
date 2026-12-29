#include "common.h"
#include "slots.h"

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
    Texture *textures;
    s32 count;
} TextureList;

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
    u8 unk1DC[8];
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

typedef struct Item {
    u8 unk0[0x44];
    u32 unk44;
    u32 unk48;
    u8 unk4C[4];
} Item;

typedef struct {
    s32 character;
    u8 unk4[8];
    void *module;
    u8 unk10[8];
    void (*setup)(void *);
    u8 unk1C[0xC4];
} Party;

typedef struct {
    s32 kind;
    u8 unk4[0xC];
    void *module;
    u8 unk14[4];
    void (*setup)(void *);
    u8 unk1C[4];
    s32 unk20;
    u8 unk24[0x1E4];
} Enemy;

typedef void (*ModuleInit)(void *);

extern s32 btlStartMode;
extern Global161804 *btlHandoff;
extern void *btlWorkBuffer;
extern s32 btlAbortStatus;
extern TextureList btlFlareTexList;
extern TextureList *btlMenuTextures;
extern u8 *btlEggSpells;
extern u8 *btlChrSkills;
extern u8 *btlChrParams;
extern u8 *btlChrRecords;
extern u8 *gLevelTables;
extern u8 *btlSkillLevels;
extern u8 *gSkills;
extern Save164F50 btlOptions;
extern Texture D_170450[];
extern Texture D_1708B0[];
extern TextureList D_1708F0;
extern void *btlArchiveBuffer;
extern s32 btlArchiveCount;
extern s32 btlArchiveBufferUsed;
extern s32 btlLoadUnit;
extern s32 btlPictureStage;
extern s32 btlPictureStep;
extern Item *gItems;
extern u8 *gPartyMoves;
extern s32 gSpecialBattle;
extern Party btlParty[4];
extern Enemy btlEnemies[8];
extern void ArchiveOpen(char *, s32);
extern void *ArchiveRead(s32, s32, void *);
extern ModuleInit ModuleEntry(void *);
extern u8 *PackEntry(void *, s32);
extern s32 BattleAlloc(s32);
extern void BtlFormationLoad(void *);
extern void EffectTexturesLoad(void);
extern void BtlChrModelLoad(void *);
extern void EnemyModelLoad(void *);

void BattleLoad(void) {
    if (btlStartMode == 0) {
        btlArchiveBuffer = BattleAlloc(0xC18);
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
        if (btlOptions.moves[0] == 1) {
            s8 *move = btlOptions.moves;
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
            D_1708F0.textures = D_1708B0;
            D_1708F0.count = 5;
            ((s32 (*)(void *)) * (s32 *)njLoadTextureSlot)(&D_1708F0);
            btlMenuTextures = &D_1708F0;
        }
    } else {
        btlChrParams = btlHandoff->unk1E4;
        btlEggSpells = btlHandoff->unk1F4;
        gPartyMoves = btlHandoff->unk1FC;
        btlChrSkills = btlHandoff->unk200;
        btlChrRecords = btlHandoff->unk1E8;
        gLevelTables = btlHandoff->unk1EC;
        btlSkillLevels = btlHandoff->unk1F8;
        gSkills = btlHandoff->unk204;
        gItems = btlHandoff->unk1F0;
        btlMenuTextures = btlHandoff->unk1D8;
    }
    EffectTexturesLoad();
    if (btlAbortStatus < 0) {
        return;
    }
    {
        Party *member;
        s32 i;

        for (i = 0, member = btlParty; i < 4; i++, member++) {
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
        Enemy *enemy;
        s32 i;

        for (i = 0, enemy = btlEnemies; i < 8; i++, enemy++) {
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
        btlFlareTexList.textures = D_170450;
        btlFlareTexList.count = 0x2B;
        ((s32 (*)(void *)) * (s32 *)njLoadTextureSlot)(&btlFlareTexList);
        BtlFormationLoad(btlWorkBuffer);
        btlLoadUnit = 0;
        btlPictureStage = 1;
        btlPictureStep = 1;
    }
}
