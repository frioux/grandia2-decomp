#include "common.h"
#include "field_debug.h"
#include "slots.h"

typedef struct  {
    s32 code;
    char *name;
} CodeName;
extern s32 D_002458D8[];
extern s32 D_002458F0[];
extern s32 D_0024591C;
extern s32 D_00245920;
extern s32 D_00245924;
extern s32 D_00245928;
extern s32 D_0024592C;
extern s32 D_00245930;
extern CodeName D_00236598[];
extern CodeName D_002365E8[];
extern CodeName D_00236608[];
extern s32 D_00239814;
extern char *func_00179D28(s32, CodeName *, s32);

void DebugDiscStatusPage(void) {
    s32 status;
    s32 file;
    char *name;
    njPrint(0xA0002, STR_0023CA08);
    status = gdFsGetDrvStat();
    if (D_002458D8[0] != status) {
        for (D_00245930 = 3; D_00245930 >= 0; D_00245930--) {
            D_002458D8[D_00245930 + 1] = D_002458D8[D_00245930];
        }
        D_002458D8[0] = status;
    }
    njPrintC(0x20005, STR_0023CA18);
    for (D_00245930 = 0; D_00245930 < 5; D_00245930++) {
        char *text = func_00179D28(D_002458D8[D_00245930], D_00236598, 10);

        if (text != 0) {
            njPrintC((((D_00245930 * 8) + 5) << 16) | 6, text);
        }
    }
    D_0024591C = gdFsGetStat(gdFsGetSysHn());
    if (D_002458F0[0] != D_0024591C) {
        for (D_00245930 = 3; D_00245930 >= 0; D_00245930--) {
            D_002458F0[D_00245930 + 1] = D_002458F0[D_00245930];
        }
        D_002458F0[0] = D_0024591C;
    }
    njPrintC(0x20007, STR_0023CA28);
    for (D_00245930 = 0; D_00245930 < 5; D_00245930++) {
        char *text = func_00179D28(D_002458F0[D_00245930], D_002365E8, 4);

        if (text != 0) {
            njPrintC((((D_00245930 * 10) + 5) << 16) | 8, text);
        }
    }
    file = gdFsGetReadingFile();
    njPrintC(0x20009, STR_0023CA38);
    if (file != 0) {
        D_00245920 = gdFsGetStat(file);
        name = func_00179D28(D_00245920, D_002365E8, 4);
        if (name != 0) {
            njPrintC(0x140009, name);
        } else {
            njPrintD(0x140009, D_00245920, 4);
        }
        D_00245924 = func_00255098(file);
        D_00245928 = gdFsGetNumRd(file);
        gdFsGetFileSize(file, &D_0024592C);
        D_00245928 = gdFsGetNumRd(file);
    } else {
        njPrintC(0x140009, STR_0023CA50);
    }
    njPrintC(0x2000A, STR_0023CA58);
    name = func_00179D28(D_00245924, D_00236608, 4);
    if (name != 0) {
        njPrintC(0x1B000A, name);
    } else {
        njPrintD(0x1B000A, D_00245924, 4);
    }
    njPrint(0x2000B, STR_0023CA70, D_00245928);
    njPrint(0x2000C, STR_0023CA80, D_0024592C);
    if ((D_00239814 % 150) == 0) {
        func_00255678(D_00239814);
    }
}
