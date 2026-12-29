/* Parked: score 4880, 4 bytes short. Loads a unit's resources; the shared ArchiveRead call of the id ranges merges differently. */
#include "common.h"

typedef struct {
    u8 bytes[0x78];
} Table;

typedef struct {
    u8 bytes[60];
} Anim;

typedef struct {
    s32 kind;
    u8 unk4[4];
    void *image;
    void *textures;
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
    void *image;
    void *body;
    void *textures;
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
extern s32 D_001656E0;
extern s32 ArchiveRead(s32, s32, void *);
extern u8 *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BtlChunkUnpackAlloc(u8 **);
extern void BtlTexListLoadPack(void *, void *);

static inline s32 ReadBody(s32 kind) {
    if (kind < 100) {
        return ArchiveRead(5, kind + 0x153, btlWorkBuffer);
    } else if (kind < 111) {
        return ArchiveRead(5, kind + 0x117, btlWorkBuffer);
    } else if (kind < 121) {
        return ArchiveRead(6, kind + 0x45, btlWorkBuffer);
    } else if (kind < 131) {
        return ArchiveRead(6, kind + 0x3F, btlWorkBuffer);
    } else if (kind < 141) {
        return ArchiveRead(6, kind + 0x39, btlWorkBuffer);
    } else if (kind < 151) {
        return ArchiveRead(6, kind + 0x32, btlWorkBuffer);
    } else if (kind < 161) {
        return ArchiveRead(6, kind + 0x2B, btlWorkBuffer);
    } else if (kind < 171) {
        return ArchiveRead(6, kind + 0x24, btlWorkBuffer);
    } else if (kind < 181) {
        return ArchiveRead(6, kind + 0x1D, btlWorkBuffer);
    } else if (kind < 191) {
        return ArchiveRead(6, kind + 0x15, btlWorkBuffer);
    } else if (kind < 201) {
        return ArchiveRead(6, kind + 0xF, btlWorkBuffer);
    }
    return 1;
}

static inline s32 ReadMotion(s32 kind) {
    if (kind < 51) {
        return ArchiveRead(9, kind + 6, btlWorkBuffer);
    } else if (kind < 100) {
        return ArchiveRead(9, kind - 0xE, btlWorkBuffer);
    } else if (kind < 111) {
        return ArchiveRead(9, kind - 0x22, btlWorkBuffer);
    } else if (kind < 121) {
        return ArchiveRead(9, kind - 0x27, btlWorkBuffer);
    } else if (kind < 131) {
        return ArchiveRead(9, kind - 0x2D, btlWorkBuffer);
    } else if (kind < 141) {
        return ArchiveRead(9, kind - 0x33, btlWorkBuffer);
    } else if (kind < 151) {
        return ArchiveRead(9, kind - 0x3A, btlWorkBuffer);
    } else if (kind < 161) {
        return ArchiveRead(9, kind - 0x41, btlWorkBuffer);
    } else if (kind < 171) {
        return ArchiveRead(9, kind - 0x48, btlWorkBuffer);
    } else if (kind < 181) {
        return ArchiveRead(9, kind - 0x4F, btlWorkBuffer);
    } else if (kind < 191) {
        return ArchiveRead(9, kind - 0x57, btlWorkBuffer);
    } else if (kind < 201) {
        return ArchiveRead(9, kind - 0x5D, btlWorkBuffer);
    }
    return 1;
}

void EnemyModelLoad(Fighter *fighter) {
    u8 *cursor;
    u8 *image;
    Anim *anims;
    Loaded *loaded;
    s32 n;
    s32 kind;

    kind = fighter->kind;
    if (kind < 100) {
        if (kind >= 51) {
            kind -= 21;
        } else {
            kind -= 1;
        }
        if (!ArchiveRead(5, kind * 5, btlWorkBuffer)) {
            return;
        }
    } else if (kind < 111) {
        if (!ArchiveRead(5, kind * 8 - 508, btlWorkBuffer)) {
            return;
        }
    } else {
        if (!ArchiveRead(6, (kind - 111) * 2, btlWorkBuffer)) {
            return;
        }
    }
    fighter->unk50 = PackEntryCopy(btlWorkBuffer, 2);
    fighter->unk54 = PackEntryCopy(btlWorkBuffer, 5);
    fighter->table = *(Table *)PackEntry(btlWorkBuffer, !D_001656E0 ? 6 : 8);
    anims = (Anim *)PackEntry(btlWorkBuffer, !D_001656E0 ? 7 : 9);
    fighter->anims[0] = anims[0];
    fighter->anims[1] = anims[1];
    fighter->anims[2] = anims[2];
    fighter->anims[3] = anims[3];
    fighter->anims[4] = anims[4];
    if (btlStartMode == 0) {
        kind = fighter->kind;
        if (kind < 100) {
            if (!ArchiveRead(5, kind + 0x153, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 111) {
            if (!ArchiveRead(5, kind + 0x117, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 121) {
            if (!ArchiveRead(6, kind + 0x45, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 131) {
            if (!ArchiveRead(6, kind + 0x3F, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 141) {
            if (!ArchiveRead(6, kind + 0x39, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 151) {
            if (!ArchiveRead(6, kind + 0x32, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 161) {
            if (!ArchiveRead(6, kind + 0x2B, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 171) {
            if (!ArchiveRead(6, kind + 0x24, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 181) {
            if (!ArchiveRead(6, kind + 0x1D, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 191) {
            if (!ArchiveRead(6, kind + 0x15, btlWorkBuffer)) {
                return;
            }
        } else if (kind < 201) {
            if (!ArchiveRead(6, kind + 0xF, btlWorkBuffer)) {
                return;
            }
        }
        cursor = PackEntry(btlWorkBuffer, 0);
        fighter->body = cursor != btlWorkBuffer ? BtlChunkUnpackAlloc(&cursor) : 0;
        cursor = PackEntry(btlWorkBuffer, 1);
        fighter->weapon = cursor != btlWorkBuffer ? BtlChunkUnpackAlloc(&cursor) : 0;
        cursor = PackEntry(btlWorkBuffer, 2);
        fighter->shadow = cursor != btlWorkBuffer ? BtlChunkUnpackAlloc(&cursor) : fighter->body;
        cursor = PackEntry(btlWorkBuffer, 3);
        fighter->extra = cursor != btlWorkBuffer ? BtlChunkUnpackAlloc(&cursor) : 0;
        if (!ReadMotion(fighter->kind)) {
            return;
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
        fighter->textures = loaded->textures;
        fighter->body = loaded->body;
        fighter->image = loaded->image;
        fighter->shadow = loaded->shadow != 0 ? loaded->shadow : fighter->body;
        fighter->weapon = loaded->weapon;
        fighter->extra = loaded->extra;
    }
}
