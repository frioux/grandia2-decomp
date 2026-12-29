#include "common.h"

typedef struct {
    u8 bytes[0x78];
} Table;

typedef struct {
    u8 bytes[60];
} Anim;

typedef struct {
    void *names;
    u32 count;
} TexList;

typedef struct MotionData MotionData;

typedef struct {
    s32 kind;
    u8 unk4[4];
    MotionData *image;
    TexList *textures;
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
} Fighter;

typedef struct {
    s32 kind;
    u8 unk4[4];
    MotionData *image;
    TexList *textures;
    void *body;
    void *weapon;
    void *shadow;
    void *extra;
} Loaded;

typedef struct {
    u8 unk0[0x34];
    s32 count;
    Loaded loaded[1];
} Party;

extern s32 btlStartMode;
extern u8 *btlWorkBuffer;
extern Party *btlHandoff;
extern s32 btlEnemyAltSet;
extern s32 ArchiveRead(s32, s32, void *);
extern u8 *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BtlChunkUnpackAlloc(u8 **);
extern void BtlTexListLoadPack(void *, void *);

void EnemyModelLoad(Fighter *fighter) {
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
        n = btlHandoff->count;
        for (loaded = btlHandoff->loaded; n > 0; n--, loaded++) {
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
