#pragma oldas
/* PARKED at score 3985: register allocation and instruction order differ. */
#include "common.h"
#include "field_debug.h"

extern s32 D_00236528;
extern s32 D_0023652C;
extern s32 D_00236530;
extern s32 D_00236534;
extern s32 D_00236538;
extern s32 D_0023653C;
extern s32 D_00236540[];
extern u8 *D_00236E44;
extern s32 D_00239ED0;
extern s32 *D_00239ED4;
extern char D_0023C508[];
extern s32 D_00245890;
extern s32 D_00245894;
extern s32 D_002458C0;
extern s32 D_002458C4;
extern s32 D_002458C8;
extern s32 D_002458CC;
extern s32 D_002458D0;
extern s32 D_002458D4;
extern u16 gFieldMap;

s32 FieldGetState(void);
void FieldMapRequest(s32 map, s32 entry);
s32 func_001FD688(s32 index);
s32 func_001FD748(s32 map);
char *func_00207788(s32 value);

#define debugColour (*(void (**)(u32))0x10081C)
#define debugTimes (*(void (**)(s32 *, s32 *))0x1017B8)

void DebugMapJumpPage(void) {
    s32 showStep = 0;
    if (gFieldPad->held & 0x200) {
        if (!(gFieldPad->held & 0x10000)) {
            if (D_00236534 != 2) {
                if (gFieldPad->pressed & 0x10) {
                    D_00236528--;
                }
                if (gFieldPad->pressed & 0x20) {
                    D_00236528++;
                }
                if (D_00236528 >= 6) {
                    D_00236528 = 0;
                }
                if (D_00236528 < 0) {
                    D_00236528 = 5;
                }
            }
            if (D_00236528 == 0) {
                D_00236530 = 0;
                if (gFieldPad->pressed & 0x40) {
                    D_00236534--;
                }
                if (gFieldPad->pressed & 0x80) {
                    D_00236534++;
                }
                if (D_00236534 >= 3) {
                    D_00236534 = 0;
                }
                if (D_00236534 < 0) {
                    D_00236534 = 2;
                }
            }
        }
        if ((*(volatile __typeof__(D_00236534) *) &(D_00236534)) == 0) {
            do {
            } while (0);
            if (D_00236528 != 2) {
                goto edited;
            }
        }
        if ((*(volatile __typeof__(D_00236534) *) &(D_00236534)) == 1) {
            if (D_00236528 != 2) {
                goto edited;
            }
        }
        if (D_00236534 == 2) {
            if (D_0023652C != D_00236534) {
                goto edited;
            }
        }
        D_00236530 = 3;
        if (gFieldPad->held & 0x10000) {
            showStep = 1;
            if (gFieldPad->pressed & 0x40) {
                D_002458D4 <<= 4;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002458D4 >>= 4;
            }
            if (D_002458D4 <= 0) {
                D_002458D4 = 1;
            }
            if (D_002458D4 >= 0x1001) {
                D_002458D4 = 0x1000;
            }
            if (gFieldPad->pressed & 0x10) {
                D_002458D0 += D_002458D4;
            }
            if (gFieldPad->pressed & 0x20) {
                D_002458D0 -= D_002458D4;
            }
            D_002458D0 = (u16) D_002458D0;
        } else {
            s32 moved = 0;
            if (gFieldPad->pressed & 0x80) {
                moved = 1;
                D_0023653C++;
            }
            do {
                if (gFieldPad->pressed & 0x40) {
                    moved++;
                    D_0023653C--;
                }
            }
            while (0);
            if (moved) {
                do {
                }
                while (0);
                if (D_0023653C < 0) {
                    D_0023653C = 0;
                }
                D_002458D0 = func_001FD688(D_0023653C);
                while (D_002458D0 == (-1)) {
                    D_0023653C--;
                    D_002458D0 = func_001FD688(D_00245890);
                }
            }
        }
        edited:
        switch (D_00236534) {
            case 0:
                switch (D_00236528) {
                case 1:
                    D_00236530 = 1;
                    if (gFieldPad->held & 0x10000) {
                    showStep++;
                    if (gFieldPad->pressed & 0x40) {
                        D_002458D4 <<= 4;
                    }
                    if (gFieldPad->pressed & 0x80) {
                        D_002458D4 >>= 4;
                    }
                    if (D_002458D4 <= 0) {
                        D_002458D4 = 1;
                    }
                    if (D_002458D4 >= 0x1001) {
                        D_002458D4 = 0x1000;
                    }
                    if (gFieldPad->pressed & 0x10) {
                        D_00245894 += D_002458D4;
                    }
                    if (gFieldPad->pressed & 0x20) {
                        D_00245894 -= D_002458D4;
                    }
                    D_00245894 = (u16) D_00245894;
                } else {
                    D_00245890 = func_001FD748(D_00245894);
                    if (gFieldPad->pressed & 0x80) {
                        D_00245890++;
                    }
                    if (gFieldPad->pressed & 0x40) {
                        D_00245890--;
                    }
                    if (D_00245890 < 0) {
                        D_00245890 = 0;
                    }
                    if (func_001FD688(D_00245890) == (-1)) {
                        D_00245890--;
                    }
                    D_00245894 = func_001FD688(D_00245890);
                }
                    break;
                case 3: {
                    u8 *flag = D_00236E44;
                    s32 value = *flag;
                    D_00236530 = 4;
                    if (gFieldPad->pressed & 0x80) {
                        value++;
                    }
                    if (gFieldPad->pressed & 0x40) {
                        value--;
                    }
                    if (value >= 4) {
                        value = 0;
                    }
                    if (value < 0) {
                        value = 3;
                    }
                    *flag = value;
                    break;
                }
                default:
                    if (D_00236528 < 0) {
                    D_00236528 = 3;
                }
                    if (D_00236528 >= 4) {
                    D_00236528 = 0;
                }
                    break;
            }
                break;
            case 1:
                if (D_00236528 == D_00236534) {
                D_00236530 = D_00236534;
                if (gFieldPad->held & 0x10000) {
                    showStep++;
                    if (gFieldPad->pressed & 0x40) {
                        D_00245894 -= 0x100;
                    }
                    if (gFieldPad->pressed & 0x80) {
                        D_00245894 += 0x100;
                    }
                    D_00245894 = (u16) D_00245894;
                } else {
                    D_00245890 = func_001FD748(D_00245894);
                    if (gFieldPad->pressed & 0x80) {
                        D_00245890++;
                    }
                    if (gFieldPad->pressed & 0x40) {
                        D_00245890--;
                    }
                    if (D_00245890 < 0) {
                        D_00245890 = 0;
                    }
                    if (func_001FD688(D_00245890) == (-1)) {
                        D_00245890--;
                    }
                    D_00245894 = func_001FD688(D_00245890);
                }
            } else {
                if (D_00236528 < 0) {
                    D_00236528 = 2;
                }
                if (D_00236528 >= 3) {
                    D_00236528 = 0;
                }
            }
                break;
            case 2:
                if (D_00236538 == (-1)) {
                D_00236528 = 0;
                if (gFieldPad->pressed & 0x20) {
                    D_00236528 = 1;
                    D_00236538 = 0;
                }
            } else {
                D_00236528 = 1;
                D_00236530 = 0x32;
                if (gFieldPad->pressed & 0x400) {
                    D_0023652C--;
                }
                if (gFieldPad->pressed & 0x10000) {
                    D_0023652C++;
                }
                if (D_0023652C < 0) {
                    D_0023652C = 0;
                }
                if (D_0023652C >= 3) {
                    D_0023652C = D_00236534;
                }
                if (D_0023652C != D_00236534) {
                    if (gFieldPad->pressed & 0x40) {
                        D_00236538--;
                    }
                    if (gFieldPad->pressed & 0x80) {
                        D_00236538++;
                    }
                    if (gFieldPad->pressed & 0x10) {
                        D_00236538 -= 8;
                    }
                    if (gFieldPad->pressed & 0x20) {
                        D_00236538 += 8;
                    }
                } else {
                    if (gFieldPad->pressed & 0x80) {
                        D_002458C0++;
                    }
                    if (gFieldPad->pressed & 0x40) {
                        D_002458C0--;
                    }
                    if (D_002458C0 < 0) {
                        D_002458C0 = 0;
                    }
                }
                if (D_00236538 < (-1)) {
                    D_00236538 = -1;
                } else {
                    switch (D_0023652C) {
                        case 0:
                            if (D_00236538 >= D_002458C8) {
                            D_00236538 = D_002458C8 - 1;
                        }
                            break;
                        case 1:
                            if (D_00236538 >= D_002458CC) {
                            D_00236538 = D_002458CC - 1;
                        }
                            break;
                    }
                }
            }
                break;
        }
    }
    if (!(gFieldPad->unkC & 0x200)) {
        if (((gFieldPad->pressed & 2) && (FieldGetState() != 1)) && (FieldGetState() != 5)) {
            if (D_00236534 == 2) {
                if (D_0023652C == D_00236534) {
                    FieldMapRequest(D_00245894, D_002458C0);
                    D_0023652C = 0;
                }
            } else {
                FieldMapRequest(D_00245894, D_002458D0);
            }
        }
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))(0xA0002, STR_0023C750);
    (*((void (**)(s32, const char *)) 0x100818))((D_00236530 + 5) | 0x10000, D_0023C508);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20004, STR_0023C760, gFieldMap);
    (*((s32 (**)(s32, const char *, ...)) 0x100810))(0x20005, STR_0023C778, D_00236534);
    if (showStep) {
        s32 digits = 0;
        s32 rest = D_002458D4;
        s32 i;
        for (i = 0; i < 4; i++) {
            rest >>= 4;
            if (rest != 0) {
                digits++;
            }
        }
        if (D_00236528 == 1) {
            (*((void (**)(s32, const char *)) 0x100818))(((0x12 - digits) << 16) | (D_00236530 + 4), STR_0023C788);
        } else {
            (*((void (**)(s32, const char *)) 0x100818))(((0x15 - digits) << 16) | (D_00236530 + 4), STR_0023C788);
        }
    }
    if (D_00236534 >= 0) {
        if (D_00236534 < 2) {
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x20006, STR_0023C790, D_00245894);
        } else
            if (D_00236534 == 2) {
            switch (D_0023652C) {
                case 0: {
                    s32 n = 0;
                    s32 index = 0;
                    s32 last = 0;
                    s32 found;
                    D_002458C4 = 0;
                    D_002458C8 = 0;
                    do {
                        found = func_001FD688(index);
                        if (found != (-1)) {
                            s32 id = func_001FD688(index);
                            if ((last & 0xFF00) != (id & 0xFF00)) {
                                last = id;
                                if (n == D_00236538) {
                                    (*((void (**)()) 0x10081C))();
                                    D_002458C4 = id;
                                } else {
                                    (*((void (**)(u32)) 0x10081C))(0xFFC0C0C0);
                                }
                                (*((void (**)(s32, const char *, ...)) 0x100810))(((((n % 8) * 5) + 2) << 16) | ((n / 8) + 7), STR_0023C7A8, id);
                                n++;
                                D_002458C8++;
                            }
                        }
                        index++;
                    }
                    while (found != (-1));
                    (*((void (**)(u32)) 0x10081C))(0xFFC0C0C0);
                    break;
                }
                case 1: {
                    s32 n = 0;
                    s32 index = 0;
                    s32 found;
                    D_00245894 = 0;
                    D_002458CC = 0;
                    do {
                        found = func_001FD688(index);
                        if (found != (-1)) {
                            s32 id = func_001FD688(index);
                            do {
                            } while (0);
                            if ((D_002458C4 & 0xFF00) == (id & 0xFF00)) {
                                if (n == D_00236538) {
                                    (*((void (**)(u32)) 0x10081C))(0xFFC00000);
                                    D_00245894 = id;
                                } else {
                                    (*((void (**)(u32)) 0x10081C))(0xFFC0C0C0);
                                }
                                (*((void (**)(s32, const char *, ...)) 0x100810))(((((n % 8) * 5) + 2) << 16) | ((n / 8) + 7), STR_0023C7A8, id);
                                n++;
                                D_002458CC++;
                            }
                        }
                        index++;
                    }
                    while (found != (-1));
                    (*((void (**)(u32)) 0x10081C))(0xFFC0C0C0);
                    break;
                }
                case 2:
                    if (D_0023652C == D_00236534) {
                    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20008, STR_0023C7B0, D_002458D0);
                }
                    break;
            }
        }
    }
    if (D_00236534 != 2) {
        s32 minutes;
        s32 seconds;
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x20008, STR_0023C7B0, D_002458D0);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x20009, STR_0023C7E8, D_00236540[*D_00236E44]);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000A, STR_0023C7F8, *D_00239ED4);
        (*((void (**)(s32 *, s32 *)) 0x1017B8))(&minutes, &seconds);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000B, STR_0023C808, minutes);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000C, STR_0023C820, seconds);
    }
    if (D_00239ED0 != 0) {
        (*((void (**)(s32, const char *)) 0x100818))(0x1000D, func_00207788(D_00239ED0));
    }
}
