#include "common.h"

typedef struct {
    u8 pad0[0x40];
    s16 wear[6];
    u8 pad4C[0x20];
} Member;

typedef struct {
    u8 pad0[0x44];
    s32 book;
    u8 pad48[8];
} Item;

typedef struct {
    u8 pad0[0x1A];
    u8 kind;
} Book;

extern Member *gMembers;
extern Item *gItemTable;
extern f32 gWornCostRate;

/* the rate the worn things leave of a cost */
f32 WornItemCostRate(s32 index, s32 magic) {
    Member *member = gMembers;
    Item *item = gItemTable;
    Book *book;
    s32 worn;
    s32 i;

    gWornCostRate = 1.0f;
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
            item = gItemTable;
            item += worn;
            book = (Book *) ((u8 *) gItemTable + item->book);
            if (magic == 0) {
                switch (book->kind) {
                    case 0x6A:
                        gWornCostRate -= 0.05f;
                        break;
                    case 0x6B:
                        gWornCostRate -= 0.1f;
                        break;
                    case 0x6C:
                        gWornCostRate -= 0.15f;
                        break;
                    case 0x6D:
                        gWornCostRate -= 0.2f;
                        break;
                    case 0x6E:
                        gWornCostRate -= 0.25f;
                        break;
                }
            } else {
                switch (book->kind) {
                    case 0x65:
                        gWornCostRate -= 0.05f;
                        break;
                    case 0x66:
                        gWornCostRate -= 0.1f;
                        break;
                    case 0x67:
                        gWornCostRate -= 0.15f;
                        break;
                    case 0x68:
                        gWornCostRate -= 0.2f;
                        break;
                    case 0x69:
                        gWornCostRate -= 0.25f;
                        break;
                }
            }
        }
    }
    return gWornCostRate;
}
