/* PARKED at score 2700: the disc rematerialises the upper half of
 * D_0024588C at each use (it gets no saved register), ours keeps it in s2. */
#include "common.h"
#include "field_debug.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} PerfStats;

extern s32 D_00236470;
extern char *D_00236490[];
extern char *D_002364D0[];
extern s8 D_00239807;
extern s8 D_00239808;
extern s32 D_00239E8C;
extern s32 D_00239EB8;
extern s32 D_00239EBC;
extern s32 D_00239EC4;
extern s32 D_00239EC8;
extern PerfStats D_0023A240;
extern s32 D_00245888;
extern s32 D_0024588C;

char *func_001FEFD0(void);
void func_0021A548(s32 value);
s32 func_0021A558(void);

#define PerfCounter (*(u32 (**)(s32))0x100420)

void DebugPerformancePage(void) {
    s32 a;
    s32 b;
    u32 busy;
    u32 total;
    u32 other;
    u32 pressed;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00245888--;
        }
        pressed = gFieldPad->pressed;
        if (pressed & 0x20) {
            D_00245888++;
        }
        if (D_00245888 >= 4) {
            D_00245888 = 0;
        }
        if (D_00245888 < 0) {
            D_00245888 = 3;
        }
        switch (D_00245888) {
        case 0:
            D_0024588C = 0;
            if (pressed & 0xC0) {
                if (D_00239808 == 1) {
                    D_00239808 = 0;
                } else {
                    D_00239808 = 1;
                }
            }
            break;
        case 1:
            D_0024588C = 1;
            if (pressed & 0x40) {
                D_00236470--;
            }
            if (pressed & 0x80) {
                D_00236470++;
            }
            if (D_00236470 >= 9) {
                D_00236470 = 0;
            }
            if (D_00236470 < 0) {
                D_00236470 = 8;
            }
            break;
        case 2:
            D_0024588C = 2;
            if (pressed & 0xC0) {
                if (D_00239807 == 1) {
                    D_00239807 = 0;
                } else {
                    D_00239807 = 1;
                }
            }
            break;
        case 3:
            D_0024588C = 3;
            if (pressed & 0xC0) {
                if (func_0021A558() != 0) {
                    func_0021A548(0);
                } else {
                    func_0021A548(1);
                }
            }
            break;
        default:
            D_0024588C = 0;
            break;
        }
    }
    (*(void (**)(PerfStats *))0x1006E8)(&D_0023A240);
    DebugPrintf(0xA0002, STR_0023C480);
    DebugPrintf(0x1A0003, STR_0023C490, STR_0023C4A0);
    DebugPrintf(0x1A0004, STR_0023C4A8, D_00239E8C);
    DebugPrintf(0x1A0005, STR_0023C4B8, STR_0023C4C8);
    DebugPrintf(0x1A0006, STR_0023C4D8, STR_0023C4E8);
    DebugPrintf(0x1A0007, STR_0023C4F8, func_001FEFD0());
    DebugPuts((D_0024588C + 4) | 0x10000, STR_0023C508);
    DebugPrintf(0x20004, STR_0023C510, D_00236490[D_00239808 & 1]);
    DebugPuts(0x20005, STR_0023C520);
    DebugPuts(0xA0005, D_002364D0[D_00236470]);
    DebugPrintf(0x20006, STR_0023C530, D_00236490[D_00239807 & 1]);
    DebugPrintf(0x20007, STR_0023C548, D_00236490[func_0021A558() & 1]);
    DebugPrintf(0x20008, STR_0023C560);
    DebugPrintf(0x20009, STR_0023C570, D_00239EC4);
    DebugPrintf(0x2000A, STR_0023C580, D_00239EC8);
    DebugPrintf(0x2000B, STR_0023C590, D_00239EB8);
    DebugPrintf(0x2000C, STR_0023C5A8, D_00239EBC);
    D_00239EB8 = 0;
    D_00239EBC = 0;
    D_00239EC8 = 0;
    D_00239EC4 = 0;
    (*(void (**)(s32 *, s32 *))0x1017B8)(&a, &b);
    DebugPuts(0x180009, STR_0023C5C0);
    DebugPrintf(0x18000A, STR_0023C5D0, a);
    DebugPrintf(0x18000B, STR_0023C5E0, b);
    busy = PerfCounter(0);
    total = PerfCounter(2);
    other = PerfCounter(1);
    DebugPuts(0x18000D, STR_0023C5F0);
    DebugPrintf(0x18000E, STR_0023C600, busy, total);
    DebugPrintf(0x18000F, STR_0023C618, other);
    DebugPrintf(0x180010, STR_0023C630, (f32)busy / (f32)total * 100.0f);
    DebugPuts(0x180011, STR_0023C640);
    DebugPrintf(0x180012, STR_0023C648, D_0023A240.unk34);
    DebugPrintf(0x180013, STR_0023C658, D_0023A240.unk38);
    DebugPuts(0x2000D, STR_0023C668);
    DebugPrintf(0x2000E, STR_0023C678, D_0023A240.unk4, D_0023A240.unk0);
    DebugPrintf(0x2000F, STR_0023C690, D_0023A240.unk8);
    DebugPuts(0x20011, STR_0023C6A0);
    DebugPrintf(0x20012, STR_0023C6B8, D_0023A240.unk20, D_0023A240.unkC);
    DebugPrintf(0x20013, STR_0023C6C8, D_0023A240.unk24, D_0023A240.unk10);
    DebugPrintf(0x20014, STR_0023C6D8, D_0023A240.unk28, D_0023A240.unk14);
    DebugPrintf(0x20015, STR_0023C6E8, D_0023A240.unk2C, D_0023A240.unk18);
    DebugPrintf(0x20016, STR_0023C6F8, D_0023A240.unk30, D_0023A240.unk1C);
}
