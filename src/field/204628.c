#include "common.h"

extern char D_00244860[];
extern char D_00244868[];
extern char D_00244870[];
extern char D_00244888[];
extern char D_00244898[];
extern char D_002448A8[];
extern char D_002448B8[];
extern char D_002448C8[];
extern char D_002448D8[];
extern char D_002448E8[];
extern char D_002448F8[];
extern char D_00244908[];
extern char D_00244918[];
extern char D_00244930[];
extern char D_00244940[];
extern char D_00244950[];

/* The text for a result code. */
char *func_00204628(s32 code) {
    switch (code) {
    case 0:
        return D_00244860;
    case -1:
        return D_00244868;
    case -0x100:
        return D_00244870;
    case -0x7F:
        return D_00244888;
    case -0x7D:
        return D_00244898;
    case -0xFF:
        return D_002448A8;
    case -0xFD:
        return D_002448B8;
    case -0xFC:
        return D_002448C8;
    case -0xFB:
        return D_002448D8;
    case -0xFA:
        return D_002448E8;
    case -0xF9:
        return D_002448F8;
    case -0xF8:
        return D_00244908;
    case -0xF7:
        return D_00244918;
    case -0xF5:
        return D_00244930;
    case -0xF0:
        return D_00244940;
    default:
        return D_00244950;
    }
}
