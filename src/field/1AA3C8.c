#include "common.h"

typedef struct {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
typedef struct {
    u8 pad0[0xC0];
    s32 row;
    s32 answer;
    s32 page;
} PageData;
typedef struct {
    u32 state;
    u8 pad4[0x38];
} CardEntry;
typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
} CardInfo;
extern s32 D_00237298;
extern PageData D_002372C0;
extern void *D_00237398;
extern s32 D_0023739C;
extern s32 D_002373A0[];
extern u16 D_002397EC;
extern s8 D_002397FD;
extern s32 D_0023A38C;
extern CardEntry *D_0023A390;
extern s8 gFieldMenuOpen;
extern s32 D_0024683C;

void FieldHeapFree(void *p);
void MsgPlaySound(s32 sound);
void func_00188CE8(void);
void func_001A1E50(s32 value);
void func_001A3E50(s32 value);
void func_001A3F60(u8 *entry);
void func_001A4540(void);
void func_001A93E8(void);
CardInfo *func_00204360(s32 page);
void func_00204AE0(s32 page);
void func_00204B48(s32 page);
void func_00204C08(s32 page);
void func_00204C30(s32 page, s32 row);
void func_00205468(s32 value);
void func_00205FC0(s32 page, s32 row);
void func_00206568(s32 page, s32 row);
void func_002065E8(void);
s32 func_0020CF50(s32 id);
s32 func_0020D130(s32 id);

void func_001AA3C8(void) {
    s32 unused[4];
    s32 page = D_002372C0.page;
    s32 count = D_002397FD ? 0x17 : 0xA;
    CardEntry *entry = D_0023A390;
    s32 answer = D_002372C0.answer;
    s32 row = D_002372C0.row;
    s32 oldPage = page;
    CardInfo *info = func_00204360(page);
    s32 i;
    void *heap;

    switch (D_00237298) {
        case 1:
            break;
        case 2:
            (*(void (**)(void *, s32, s32))0x10199C)(D_0023A390, 0, count * sizeof(CardEntry));
            for (i = 0; i < count; i++) {
                func_00205FC0(page, i);
                if ((entry->state == 0xFFFFFF01) || (entry->state == 0xFFFFFF03)) {
                    D_00237298 = 0;
                    func_001A3F60((u8 *)&D_0023A390[row]);
                    return;
                }
                entry++;
            }
            func_001A93E8();
            func_001A3F60((u8 *)&D_0023A390[row]);
            D_00237298 = 0;
            break;
        default:
            if ((entry->state != 0xFFFFFF01) && (info->unk4C != 1)) {
                D_00237298 = 1;
            }
            if (D_002397EC == 0xE800) {
                if (gFieldPad->pressed & 0x20) {
                    row++;
                }
                if (gFieldPad->pressed & 0x10000) {
                    page++;
                }
                if (gFieldPad->pressed & 0x10) {
                    row--;
                }
                if (gFieldPad->pressed & 0x20000) {
                    page--;
                }
                if (row < 0) {
                    D_0024683C = count - 6;
                    row = count - 1;
                    func_001A93E8();
                }
                if (row >= count) {
                    row = 0;
                    D_0024683C = 0;
                    func_001A93E8();
                }
                if (page < 0) {
                    page = 1;
                }
                if (page >= 2) {
                    page = 0;
                }
                if (row >= (D_0024683C + 6)) {
                    D_0024683C++;
                    func_001A93E8();
                }
                if (row < D_0024683C) {
                    D_0024683C--;
                    func_001A93E8();
                }
                if (gFieldPad->pressed & 0x30) {
                    MsgPlaySound(1);
                    func_001A3F60((u8 *)&D_0023A390[row]);
                }
                if (gFieldPad->pressed & 0x30000) {
                    MsgPlaySound(1);
                    func_00204B48(oldPage);
                    func_00204AE0(page);
                    D_00237298 = 1;
                }
                if (gFieldPad->pressed & 4) {
                    if (D_0023A390[row].state == 0) {
                        MsgPlaySound(2);
                        D_002397EC = 0xE810;
                    } else {
                        MsgPlaySound(4);
                    }
                }
                if (gFieldPad->pressed & 2) {
                    MsgPlaySound(3);
                    func_00204C08(oldPage);
                    func_00188CE8();
                    func_001A3E50(1);
                    gFieldMenuOpen = 3;
                    gFieldPad->held = 0;
                    gFieldPad->pressed = 0;
                }
            } else {
                if (gFieldPad->pressed & 0x40) {
                    MsgPlaySound(1);
                    answer = 0;
                }
                if (gFieldPad->pressed & 0x80) {
                    MsgPlaySound(1);
                    answer = 1;
                }
                if (gFieldPad->pressed & 4) {
                    MsgPlaySound(2);
                    if (answer == 0) {
                        func_001A4540();
                        for (i = 0; i < D_0023739C; i++) {
                            func_0020D130(D_002373A0[i]);
                        }
                        func_00206568(page, row);
                        while ((*(s32 (**)(s32))0x1002A0)(page) != 0) {
                        }
                        func_002065E8();
                        func_00205468(D_0023A38C);
                        D_00237298 = 1;
                        func_00204C08(page);
                        func_00188CE8();
                        func_001A1E50(1);
                        heap = D_00237398;
                        gFieldMenuOpen = 0;
                        FieldHeapFree(heap);
                        func_001A4540();
                        for (i = 0; i < D_0023739C; i++) {
                            func_0020CF50(D_002373A0[i]);
                        }
                    }
                    D_002397EC = 0xE800;
                }
                if (gFieldPad->pressed & 2) {
                    MsgPlaySound(3);
                    D_002397EC = 0xE800;
                }
            }
            break;
    }
    D_002372C0.answer = answer;
    D_002372C0.row = row;
    D_002372C0.page = page;
    func_00204C30(page, row);
}
