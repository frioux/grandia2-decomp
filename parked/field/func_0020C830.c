/* score 255 - register choice for the cached member count */
#include "common.h"

typedef struct  {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x20];
    u8 *image;
    u8 pad28[8];
    s32 *flags;
} S20C830Data;
typedef struct  {
    s32 used;
    S20C830Data data;
} S20C830Slot;
typedef struct  {
    s32 count;
    S20C830Slot slots[1];
} S20C830List;
typedef struct  {
    u8 bytes[0x80];
} S20C830Image;
typedef struct  {
    u8 pad0[2];
    s16 count;
    S20C830Data *order[4];
    S20C830Data *display[6];
} S20C830Party;
extern S20C830List *D_0023A8EC;
extern u32 *D_00239E58;
extern S20C830Party D_00239840;
extern S20C830Data D_248438[6];
extern S20C830Image D_248138[6];
extern s32 D_0023A890[];

void func_0020C830(void) {
    s32 which;
    s32 i;
    s32 j;
    s32 k;
    s32 inserted;
    s32 key;
    S20C830Data *data;
    s16 temp_new;
    *D_00239E58 &= ~1;
    temp_new = D_00239840.count;
    if (temp_new >= 2) {
        which = 1;
    }
    if (temp_new == 1) {
        which = 0;
    }
    if (temp_new > 0) {
        for (i = 0; i < 6; i++) {
            D_248138[i] = *((S20C830Image *) D_0023A8EC->slots[which].data.image);
            D_248438[i] = D_0023A8EC->slots[which].data;
            D_248438[i].image = (u8 *) (&D_248138[i]);
        }
    }
    for (i = 0; i < temp_new; i++) {
        D_0023A8EC->slots[i].data.flags = D_00239E58;
        key = D_0023A890[D_0023A8EC->slots[i].data.id];
        inserted = 0;
        for (j = 0; j < i; j++) {
            if (key < D_0023A890[D_0023A8EC->slots[j].data.id]) {
                for (k = j; k < i; k++) {
                    D_00239840.order[k + 1] = D_00239840.order[k];
                }
                D_00239840.order[j] = &D_0023A8EC->slots[i].data;
                inserted = 1;
            }
        }
        if (!inserted) {
            D_00239840.order[j] = &D_0023A8EC->slots[i].data;
        }
    }
    do {
        do {
            if (temp_new != 0) {
                for (i = 5; i >= 0; i--) {
                    D_00239840.display[i] = &D_248438[i];
                }
            }
        }
        while (0);
    }
    while (0);
}
