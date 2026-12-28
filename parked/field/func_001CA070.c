/* Score 175: right length; registers, operands or order differ. */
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

extern Member1CA070 *D_0023A360;
extern Item1CA070 *D_0023A368;
extern f32 D_00246C80;

/* the rate the worn things leave of a cost */
f32 func_001CA070(s32 index, s32 magic) {
    Member1CA070 *member = D_0023A360;
    u32 i;
    s32 id;
    //{
    Item1CA070 **new_var;
    //|
    Item1CA070 **new_var;
    //}
    D_00246C80 = 1.0f;
    member += index;
    for (i = 0; ((s32) i) < 6; i++) {
        switch (i) {
            case 0:
                id = member->wear[0];
                break;
            case 1:
                id = member->wear[1];
                break;
            case 2:
                id = member->wear[2];
                break;
            case 3:
                id = member->wear[3];
                break;
            case 4:
                id = member->wear[4];
                break;
            case 5:
                id = member->wear[5];
                break;
        }
        //{
        new_var = &D_0023A368;
        if (id != (-1)) {
            Item1CA070 *item = *new_var;
            Item1CA070 *items = item;
            Book1CA070 *book;
            item += id;
            book = (Book1CA070 *) (((u8 *) items) + item->book);
        //|
        if (id != (-1)) {
            Item1CA070 *items = D_0023A368;
            Book1CA070 *book = (Book1CA070 *)((u8 *)items + items[id].book);
        //|
        if (id != (-1)) {
            Book1CA070 *book = (Book1CA070 *)((u8 *)D_0023A368 + D_0023A368[id].book);
        //|
        if (id != (-1)) {
            Book1CA070 *book;

            book = (Book1CA070 *)(D_0023A368[id].book + (u8 *)D_0023A368);
        //|
        if (id != (-1)) {
            u8 *base = (u8 *)D_0023A368;
            Book1CA070 *book = (Book1CA070 *)(base + ((Item1CA070 *)base)[id].book);
        //}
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
