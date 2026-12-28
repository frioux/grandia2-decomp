#include "common.h"

typedef struct {
    u8 unk0[2];
    u16 unk2;
    u8 unk4[0x36];
    u16 unk3A;
    u8 unk3C[0x10];
    s32 state;
    u8 unk50[4];
    s32 unk54;
    u32 file;
} Card17DE50;

extern Card17DE50 *func_00179FA8(s32);
extern s32 func_0017A6F8();
extern s32 func_0017A760();
extern s32 func_0017A818();
extern s32 func_0017AA10();
extern s32 func_0017B1C0();
extern s32 D_00187C28;

void func_0017DE50(s32 slot, s32 *flags) {
    u8 stat[0x20];
    u8 name[0x10];
    s32 count;
    s32 i;
    s32 end;
    Card17DE50 *card;
    s32 n;

    count = 10;
    if (D_00187C28 != 0) {
        count = 0x17;
    }
    if (slot != 0xFF) {
        i = slot;
        end = i + 1;
    } else {
        i = 0;
        end = 2;
    }
    (*(s32 (**)(s32, s32, s32, s32))0x100250)(0, 0, 0, 0);
    for (; i < end; i++) {
        card = func_00179FA8(i);
        *flags &= ~(0x10101 << i);
        if (card->state == 1) {
            if (card->file <= 0xFFFEFFFFU) {
                *flags |= 1 << i;
                func_0017A6F8(i);
                do {
                    func_0017A818(i, 0);
                } while (func_0017B1C0() != 6);
                card = func_00179FA8(i);
                if (card->unk3A >= 0x82 || card->unk2 == 0) {
                    *flags |= 1 << (i + 8);
                }
                for (n = 0; n < count; n++) {
                    func_0017AA10(n & 0xFF, name);
                    if ((*(s32 (**)(s32, u8 *, u8 *))0x100240)(i, name, stat) == 0) {
                        *flags |= 1 << (i + 0x10);
                        n = count;
                    }
                }
                func_0017A760(i);
                do {
                    func_0017A818(i, 0);
                } while (func_0017B1C0() != 6);
            } else {
                goto clear;
            }
        }
        if (card->file > 0xFFFEFFFFU) {
        clear:
            card->state = 0;
            card->unk54 = 0;
            card->file = 0;
        }
    }
}
