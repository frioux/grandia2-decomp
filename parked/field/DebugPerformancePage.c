/* PARKED at score 350: the disc rematerialises the upper half of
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
    s16 temp_new;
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
    (*((void (**)(PerfStats *)) 0x1006E8))(&D_0023A240);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0xA0002, STR_0023C480);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x1A0003, STR_0023C490, STR_0023C4A0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x1A0004, STR_0023C4A8, D_00239E8C);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x1A0005, STR_0023C4B8, STR_0023C4C8);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x1A0006, STR_0023C4D8, STR_0023C4E8);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x1A0007, STR_0023C4F8, func_001FEFD0());
    (*((s32 (**)(s32, const char *)) 0x100818))((D_0024588C + 4) | 0x10000, STR_0023C508);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20004, STR_0023C510, D_00236490[D_00239808 & 1]);
    (*((void (**)(s32, const char *)) 0x100818))(0x20005, STR_0023C520);
    (*((void (**)(s32, const char *)) 0x100818))(0xA0005, D_002364D0[D_00236470]);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20006, STR_0023C530, D_00236490[D_00239807 & 1]);
    temp_new = func_0021A558() & 1;
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20007, STR_0023C548, D_00236490[temp_new]);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20008, STR_0023C560);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20009, STR_0023C570, D_00239EC4);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000A, STR_0023C580, D_00239EC8);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000B, STR_0023C590, D_00239EB8);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000C, STR_0023C5A8, D_00239EBC);
    D_00239EB8 = 0;
    D_00239EBC = 0;
    D_00239EC8 = 0;
    D_00239EC4 = 0;
    (*((void (**)(s32 *, s32 *)) 0x1017B8))(&a, &b);
    (*((void (**)(s32, const char *)) 0x100818))(0x180009, STR_0023C5C0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x18000A, STR_0023C5D0, a);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x18000B, STR_0023C5E0, b);
    busy = (*((u32 (**)(s32)) 0x100420))(0);
    total = (*((u32 (**)(s32)) 0x100420))(2);
    other = (*((u32 (**)(s32)) 0x100420))(1);
    (*((void (**)(s32, const char *)) 0x100818))(0x18000D, STR_0023C5F0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x18000E, STR_0023C600, busy, total);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x18000F, STR_0023C618, other);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x180010, STR_0023C630, (((f32) busy) / ((f32) total)) * 100.0f);
    (*((void (**)(s32, const char *)) 0x100818))(0x180011, STR_0023C640);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x180012, STR_0023C648, D_0023A240.unk34);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x180013, STR_0023C658, D_0023A240.unk38);
    (*((void (**)(s32, const char *)) 0x100818))(0x2000D, STR_0023C668);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000E, STR_0023C678, D_0023A240.unk4, D_0023A240.unk0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000F, STR_0023C690, D_0023A240.unk8);
    (*((void (**)(s32, const char *)) 0x100818))(0x20011, STR_0023C6A0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20012, STR_0023C6B8, D_0023A240.unk20, D_0023A240.unkC);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20013, STR_0023C6C8, D_0023A240.unk24, D_0023A240.unk10);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20014, STR_0023C6D8, D_0023A240.unk28, D_0023A240.unk14);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20015, STR_0023C6E8, D_0023A240.unk2C, D_0023A240.unk18);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20016, STR_0023C6F8, D_0023A240.unk30, D_0023A240.unk1C);
}
