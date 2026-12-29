/* Score 40: v0, v1 and a0 are dealt out differently where the item is looked up. */
#include "common.h"

typedef struct {
    u8 pad0[0x40];
    s16 wear[6];
    u8 pad4C[0x20];
} Member1CA070;

typedef struct {
    u8 pad0[0x44];
    s32 book;
    u8 pad48[8];
} Item1CA070;

typedef struct {
    u8 pad0[0x1A];
    u8 kind;
} Book1CA070;

extern Member1CA070 *gMembers;
extern Item1CA070 *mapModelTable;
extern f32 D_00246C80;

/* the rate the worn things leave of a cost */
f32 WornItemCostRate(s32 index, s32 magic) {
    Member1CA070 *member = gMembers;
    Item1CA070 *items;
    Item1CA070 *item = mapModelTable;
    Book1CA070 *book;
    s32 worn;
    s32 i;

    D_00246C80 = 1.0f;
    member += index;
    for (i = 0; i < 6; i++) {
        switch (i) {
            case 0:
                worn = member->wear[0];
                break;
            case 1:
                worn = member->wear[1];
                break;
            case 2:
                worn = member->wear[2];
                break;
            case 3:
                worn = member->wear[3];
                break;
            case 4:
                worn = member->wear[4];
                break;
            case 5:
                worn = member->wear[5];
                break;
        }
        if (worn != -1) {
            {
                do {
                    item = mapModelTable;
                    items = item;
                    item += worn;
                    book = (Book1CA070 *) ((u8 *) items + item->book);
                } while (0);
            }
            if (magic == 0) {
                switch (book->kind) {
                    case 0x6A:
                        D_00246C80 -= 0.05f;
                        break;
                    case 0x6B:
                        D_00246C80 -= 0.1f;
                        break;
                    case 0x6C:
                        D_00246C80 -= 0.15f;
                        break;
                    case 0x6D:
                        D_00246C80 -= 0.2f;
                        break;
                    case 0x6E:
                        D_00246C80 -= 0.25f;
                        break;
                }
            } else {
                switch (book->kind) {
                    case 0x65:
                        D_00246C80 -= 0.05f;
                        break;
                    case 0x66:
                        D_00246C80 -= 0.1f;
                        break;
                    case 0x67:
                        D_00246C80 -= 0.15f;
                        break;
                    case 0x68:
                        D_00246C80 -= 0.2f;
                        break;
                    case 0x69:
                        D_00246C80 -= 0.25f;
                        break;
                }
            }
        }
    }
    return D_00246C80;
}
