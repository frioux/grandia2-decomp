#include "common.h"
#include "field_debug.h"

typedef struct {
    s8 kind;
    u8 pad1;
    u16 id; /* 3 bits, 5 bits, 8 bits */
    s16 unk4;
    u16 flags;
} Occlusion;

extern char D_0023EAD0[];
extern char D_0023EAF8[];
extern char D_0023EB00[];
extern char D_0023EB80[];
extern char D_0023EB90[];
extern char D_0023EBA0[];
extern char D_0023EBB0[];
extern char D_0023EBC0[];
extern char D_0023EBD0[];
extern char D_0023EBE0[];
extern char *D_00236B90[]; /* kind names */
extern s32 D_00236BC0;     /* row */
extern s32 D_00236BC4;     /* entry shown */
extern s32 D_00246648;     /* cursor line */
extern s32 D_0024664C;     /* and column */
extern void func_001E40D8(s16);
extern Occlusion *func_001F2B68(s32);
extern s32 func_001F2BD8(void);
extern void func_001F3008(s16);
extern void func_001F30C0(s16);

/* "OCCS": shows one occlusion entry and switches it */
void func_0018B240(void) {
    Occlusion *entry;
    s32 count;

    count = func_001F2BD8();
    if (count > 0) {
        if (D_00236BC4 >= count) {
            D_00236BC4 = count - 1;
        }
        entry = func_001F2B68(D_00236BC4);
        if (gFieldPad->held & 0x200) {
            if ((gFieldPad->pressed & 0x10) && D_00236BC0 > 0) {
                D_00236BC0 -= 1;
                if (D_00236BC0 < 0) {
                    D_00236BC0 = 2;
                }
            } else if (gFieldPad->pressed & 0x20) {
                D_00236BC0 += 1;
                if (D_00236BC0 >= 3) {
                    D_00236BC0 = 0;
                }
            }
            if (gFieldPad->held & 0x200) {
                switch (D_00236BC0) {
                case 0:
                    if (gFieldPad->pressed & 0x40) {
                        D_00236BC4 -= 1;
                        if (D_00236BC4 < 0) {
                            D_00236BC4 = 0;
                        }
                    }
                    if (gFieldPad->pressed & 0x80) {
                        D_00236BC4 += 1;
                        if (D_00236BC4 >= count) {
                            D_00236BC4 = count - 1;
                        }
                    }
                    D_00246648 = 1;
                    D_0024664C = 4;
                    break;
                case 1:
                    if (gFieldPad->held & 0x82) {
                        func_001F3008(D_00236BC4);
                    } else if (gFieldPad->held & 0x40) {
                        func_001F30C0(D_00236BC4);
                    }
                    D_00246648 = 1;
                    D_0024664C = 5;
                    break;
                case 2:
                    if (gFieldPad->held & 2) {
                        func_001E40D8(D_00236BC4);
                    }
                    D_00246648 = 1;
                    D_0024664C = 6;
                    break;
                }
            }
        }
        DebugPrintf(0xA0002, STR_0023EE58, count - 1);
        DebugPuts((D_00246648 << 16) | D_0024664C, D_0023EAD0);
        DebugPrintf(0x20004, STR_0023EE68, D_00236BC4);
        DebugPrintf(0x20003, STR_0023EE78, (entry->id >> 13) & 3);
        DebugPrintf(0xE0003, D_0023EAF8, (entry->id >> 8) & 0x1F);
        DebugPrintf(0x160003, D_0023EB00, (u8)entry->id);
        if (entry->flags & 0x10) {
            DebugPuts(0x20005, STR_0023EE88);
        } else {
            DebugPuts(0x20005, STR_0023EE98);
        }
        if (entry->flags & 0x20) {
            DebugPuts(0x20006, STR_0023EEB0);
        } else {
            DebugPuts(0x20006, STR_0023EEC0);
        }
        DebugPrintf(0x160004, D_0023EB80, D_00236B90[entry->kind]);
        DebugPrintf(0x160005, D_0023EB90, entry->unk4);
        if (entry->flags & 1) {
            DebugPuts(0x160006, D_0023EBA0);
        } else {
            DebugPuts(0x160006, D_0023EBB0);
        }
        if (entry->flags & 2) {
            DebugPuts(0x160007, D_0023EBC0);
        } else {
            DebugPuts(0x160007, D_0023EBD0);
        }
        DebugPrintf(0x160008, D_0023EBE0, (s16)entry->flags);
    }
}
