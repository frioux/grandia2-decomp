/* Parked: score 2395. Loads the battle common data, the party and the enemy modules; the address halves of the loaded pointers and the saved registers differ. */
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
    TextureList *unk1D8;
    u8 unk1DC[8];
    void *unk1E4;
    void *unk1E8;
    void *unk1EC;
    void *unk1F0;
    void *unk1F4;
    void *unk1FC;
    void *unk1F8;
    void *unk204;
    void *unk200;
} Global161804;

typedef struct {
    u8 unk0[0x24];
    s8 moves[0x400];
} Save164F50;

typedef struct {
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

extern s32 D_00161800;
extern Global161804 *D_00161804;
extern void *D_00161878;
extern s32 D_00161884;
extern TextureList D_00161AB8;
extern TextureList *D_00161AD4;
extern void *D_00161AF4;
extern void *D_00161AFC;
extern u32 D_00161B00;
extern void *D_00161B04;
extern u32 D_00161B08;
extern u32 D_00161B0C;
extern u32 D_00161B10;
extern Save164F50 D_00164F50;
extern Texture D_170450[];
extern Texture D_1708B0[];
extern TextureList D_1708F0;
extern void *D_0017043C;
extern s32 D_00170440;
extern s32 D_00170444;
extern s32 D_0017042C;
extern s32 D_00170430;
extern s32 D_00170434;
extern Item *gItems;
extern u32 gPartyMoves;
extern s32 gSpecialBattle;
extern Party D_00163708[4];
extern Enemy D_00163A88[8];
extern void ArchiveOpen(char *, s32);
extern s32 ArchiveRead(s32, s32, void *);
extern ModuleInit ModuleEntry(void *);
extern u8 *PackEntry(void *, s32);
extern void *func_0010F410(s32);
extern void func_00119F30(void *);
extern void func_00131490(void);
extern void func_00145D78(void *);
extern void func_00146338(void *);

void BattleLoad(void) {
    s32 i;
    s32 i_n1;
    s32 j;

    if (D_00161800 == 0) {
        D_0017043C = func_0010F410(0xC18);
        D_00170440 = 1;
        D_00170444 = 0;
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
    if (D_00161800 == 0) {
        if ((gPartyMoves = ArchiveRead(2, 7, 0)) == 0 || (D_00161B00 = ArchiveRead(2, 8, 0)) == 0
            || (D_00161B08 = ArchiveRead(2, 0xA, 0)) == 0 || (D_00161B0C = ArchiveRead(2, 0xC, 0)) == 0
            || (D_00161B10 = ArchiveRead(2, 9, 0)) == 0 || (gItems = ArchiveRead(2, 6, 0)) == 0) {
            return;
        }
        if (D_00164F50.moves[0] == 1) {
            s32 k;

            for (k = 0; k < 0x400; k++) {
                if (gItems[k].unk44 == 0xFFFFFFFF && gItems[k].unk48 == gItems[k].unk44) {
                    D_00164F50.moves[k] = 0;
                } else {
                    D_00164F50.moves[k] = 0xA;
                }
            }
        }
        if (ArchiveRead(2, 0x10, D_00161878) == 0) {
            return;
        }
        {
            Font font;
            Image images[5];
            Header header;
            s32 magic;
            u32 *flags;

            font.data = PackEntry(D_00161878, 0) + 0x10;
            font.unk4 = 6;
            font.unkA = 0x100;
            font.unk6 = 0;
            font.unk8 = 0;
            (*(void (**)(s32, s32))0x1009E8)(6, 0x100);
            (*(void (**)(s32, s16, void *))0x1009E4)(0, font.unkA, font.data);
            {
                Image *image = images;
                Texture *texture = D_1708B0;

                for (i_n1 = 0; i_n1 < 5; i_n1++, image++, texture++) {
                    (*(void (**)(void *, void *, s32, s32, s32))0x100A18)(image, PackEntry(D_00161878, i_n1 + 1), 0, 0, 0);
                    flags = (*(u32 *(**)(void *, s32 *, s32))0x100778)(&header, &magic, image->name);
                    if (flags != 0) {
                        flags -= 2;
                        *flags |= 0x8000;
                    }
                    (*(void (**)(void *, void *, s32, s32))0x100A20)(texture, image, 0, 0x40000000);
                }
            }
            D_1708F0.textures = D_1708B0;
            D_1708F0.count = 5;
            (*(s32 (**)(void *))0x10077C)(&D_1708F0);
            D_00161AD4 = &D_1708F0;
        }
    } else {
        D_00161B00 = (s32)D_00161804->unk1E4;
        D_00161AF4 = D_00161804->unk1F4;
        gPartyMoves = (s32)D_00161804->unk1FC;
        D_00161AFC = D_00161804->unk200;
        D_00161B04 = D_00161804->unk1E8;
        D_00161B08 = D_00161804->unk1EC;
        D_00161B0C = D_00161804->unk1F8;
        D_00161B10 = D_00161804->unk204;
        gItems = D_00161804->unk1F0;
        D_00161AD4 = D_00161804->unk1D8;
    }
    func_00131490();
    if (D_00161884 < 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        Party *member = &D_00163708[i];
        ModuleInit init;

        if (member->character != 0) {
            member->module = ArchiveRead(1, member->character - 1, 0);
            (*(void (**)(s32))0x103E64)(0);
            (*(void (**)(s32))0x103E64)(0);
            (*(void (**)(s32))0x103E64)(2);
            if (member->module == 0) {
                return;
            }
            init = ModuleEntry(member->module);
            (*(void (**)(s32))0x103E64)(0);
            (*(void (**)(s32))0x103E64)(2);
            init(member);
            func_00145D78(member);
            if (D_00161884 < 0) {
                return;
            }
            if (member->setup != 0) {
                member->setup(member);
            }
            if (D_00161884 < 0) {
                return;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        Enemy *enemy = &D_00163A88[j];
        ModuleInit init;
        s32 kind = enemy->kind;

        if (kind != 0) {
            switch (kind) {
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
            if (kind < 0x33) {
                enemy->module = ArchiveRead(1, kind + 6, 0);
            } else if (kind < 0x64) {
                enemy->module = ArchiveRead(1, kind - 0xE, 0);
            } else if (kind < 0x6F) {
                enemy->module = ArchiveRead(1, kind + 0x21, 0);
            } else if (kind < 0x79) {
                gSpecialBattle = 1;
                enemy->module = ArchiveRead(1, kind + 0x1C, 0);
            } else if (kind < 0x83) {
                gSpecialBattle = 2;
                enemy->module = ArchiveRead(1, kind + 0x16, 0);
            } else if (kind < 0x8D) {
                gSpecialBattle = 3;
                enemy->module = ArchiveRead(1, kind + 0x10, 0);
            } else if (kind < 0x97) {
                gSpecialBattle = 4;
                enemy->module = ArchiveRead(1, kind + 9, 0);
            } else if (kind < 0xA1) {
                gSpecialBattle = 5;
                enemy->module = ArchiveRead(1, kind + 2, 0);
            } else if (kind < 0xAB) {
                gSpecialBattle = 6;
                enemy->module = ArchiveRead(1, kind - 5, 0);
            } else if (kind < 0xB5) {
                gSpecialBattle = 7;
                enemy->module = ArchiveRead(1, kind - 0xC, 0);
            } else if (kind < 0xBF) {
                gSpecialBattle = 8;
                enemy->module = ArchiveRead(1, kind - 0x14, 0);
            } else if (kind < 0xC9) {
                gSpecialBattle = 9;
                enemy->module = ArchiveRead(1, kind - 0x1A, 0);
            }
            (*(void (**)(s32))0x103E64)(0);
            (*(void (**)(s32))0x103E64)(0);
            (*(void (**)(s32))0x103E64)(2);
            if (enemy->module == 0) {
                return;
            }
            enemy->unk20 = 0;
            init = ModuleEntry(enemy->module);
            (*(void (**)(s32))0x103E64)(0);
            (*(void (**)(s32))0x103E64)(2);
            init(enemy);
            func_00146338(enemy);
            if (D_00161884 < 0) {
                return;
            }
            if (enemy->setup != 0) {
                enemy->setup(enemy);
            }
            if (D_00161884 < 0) {
                return;
            }
        }
    }
    if (ArchiveRead(2, 0, D_00161878) != 0) {
        Image images[0x2B];
        Header header;
        s32 magic;
        u32 *flags;

        Image *image = images;
        Texture *texture = D_170450;

        for (i = 0; i < 0x2B; i++, image++, texture++) {
            (*(void (**)(void *, void *, s32, s32, s32))0x100A18)(image, PackEntry(D_00161878, i), 0, 0, 0);
            flags = (*(u32 *(**)(void *, s32 *, s32))0x100778)(&header, &magic, image->name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            (*(void (**)(void *, void *, s32, s32))0x100A20)(texture, image, 0, 0x40000000);
        }
        D_00161AB8.textures = D_170450;
        D_00161AB8.count = 0x2B;
        (*(void (**)(void *))0x10077C)(&D_00161AB8);
        func_00119F30(D_00161878);
        D_0017042C = 0;
        D_00170430 = 1;
        D_00170434 = 1;
    }
}
