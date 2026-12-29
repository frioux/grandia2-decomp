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
extern u8 *D_00161878;
extern Party *D_00161804;
extern s32 D_001656E0;
extern s32 ArchiveRead(s32, s32, void *);
extern u8 *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *func_0010F748(u8 **);
extern void func_0010F878(void *, void *);

void func_00146338(Fighter *fighter) {
    u8 *cursor;
    u8 *image;
    Anim *anims;
    Loaded *loaded;
    s32 n;

    if (fighter->kind < 100) {
        if (!ArchiveRead(5, (fighter->kind < 51 ? fighter->kind - 1 : fighter->kind - 21) * 5, D_00161878)) {
            return;
        }
    } else if (fighter->kind < 111) {
        if (!ArchiveRead(5, fighter->kind * 8 - 508, D_00161878)) {
            return;
        }
    } else {
        if (!ArchiveRead(6, (fighter->kind - 111) * 2, D_00161878)) {
            return;
        }
    }
    fighter->unk50 = PackEntryCopy(D_00161878, 2);
    fighter->unk54 = PackEntryCopy(D_00161878, 5);
    fighter->table = *(Table *)PackEntry(D_00161878, !D_001656E0 ? 6 : 8);
    anims = (Anim *)PackEntry(D_00161878, !D_001656E0 ? 7 : 9);
    fighter->anims[0] = anims[0];
    fighter->anims[1] = anims[1];
    fighter->anims[2] = anims[2];
    fighter->anims[3] = anims[3];
    fighter->anims[4] = anims[4];
    if (btlStartMode == 0) {
        if (fighter->kind < 100) {
            if (!ArchiveRead(5, fighter->kind + 339, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 111) {
            if (!ArchiveRead(5, fighter->kind + 279, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 121) {
            if (!ArchiveRead(6, fighter->kind + 69, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 131) {
            if (!ArchiveRead(6, fighter->kind + 63, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 141) {
            if (!ArchiveRead(6, fighter->kind + 57, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 151) {
            if (!ArchiveRead(6, fighter->kind + 50, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 161) {
            if (!ArchiveRead(6, fighter->kind + 43, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 171) {
            if (!ArchiveRead(6, fighter->kind + 36, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 181) {
            if (!ArchiveRead(6, fighter->kind + 29, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 191) {
            if (!ArchiveRead(6, fighter->kind + 21, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 201) {
            if (!ArchiveRead(6, fighter->kind + 15, D_00161878)) {
                return;
            }
        }
        cursor = PackEntry(D_00161878, 0);
        if (cursor != D_00161878) {
            fighter->body = func_0010F748(&cursor);
        } else {
            fighter->body = 0;
        }
        cursor = PackEntry(D_00161878, 1);
        if (cursor != D_00161878) {
            fighter->weapon = func_0010F748(&cursor);
        } else {
            fighter->weapon = 0;
        }
        cursor = PackEntry(D_00161878, 2);
        if (cursor != D_00161878) {
            fighter->shadow = func_0010F748(&cursor);
        } else {
            fighter->shadow = fighter->body;
        }
        cursor = PackEntry(D_00161878, 3);
        if (cursor != D_00161878) {
            fighter->extra = func_0010F748(&cursor);
        } else {
            fighter->extra = 0;
        }
        if (fighter->kind < 51) {
            if (!ArchiveRead(9, fighter->kind + 6, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 100) {
            if (!ArchiveRead(9, fighter->kind - 14, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 111) {
            if (!ArchiveRead(9, fighter->kind - 34, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 121) {
            if (!ArchiveRead(9, fighter->kind - 39, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 131) {
            if (!ArchiveRead(9, fighter->kind - 45, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 141) {
            if (!ArchiveRead(9, fighter->kind - 51, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 151) {
            if (!ArchiveRead(9, fighter->kind - 58, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 161) {
            if (!ArchiveRead(9, fighter->kind - 65, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 171) {
            if (!ArchiveRead(9, fighter->kind - 72, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 181) {
            if (!ArchiveRead(9, fighter->kind - 79, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 191) {
            if (!ArchiveRead(9, fighter->kind - 87, D_00161878)) {
                return;
            }
        } else if (fighter->kind < 201) {
            if (!ArchiveRead(9, fighter->kind - 93, D_00161878)) {
                return;
            }
        }
        image = PackEntry(D_00161878, 0);
        if (image[2] == 'T') {
            fighter->textures = func_0010F748(&image);
        } else {
            fighter->textures = 0;
        }
        fighter->image = func_0010F748(&image);
        if (fighter->textures != 0) {
            func_0010F878(D_00161878, fighter->textures);
        }
    } else {
        n = D_00161804->count;
        for (loaded = D_00161804->loaded; n > 0; n--, loaded++) {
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
