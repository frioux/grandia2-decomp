#include "common.h"

extern char D_0023D4E0[];
extern char D_0023D4F0[];

s32 DebugLoadFile(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    (*(s32 (**)(char *))0x100300)(D_0023D4E0);
    file = (*(s32 (**)(char *, s32))0x100384)(name, 0);
    if (file == 0) {
        return 0;
    }
    {
        (*(s32 (**)(s32, s32 *))0x100354)(file, info);
        (*(s32 (**)(s32, s32 *))0x100350)(file, &info[1]);
        data = (*(s32 (**)(s32))0x1017A8)(info[1] << 11);
        (*(s32 (**)(s32, s32, s32))0x10038C)(file, info[1], data);
        (*(void (**)(s32))0x100308)(file);
        (*(s32 (**)(char *))0x100300)(D_0023D4F0);
    }
    return data;
}

s32 func_001815F0(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    (*(s32 (**)(char *))0x100300)(D_0023D4E0);
    file = (*(s32 (**)(char *, s32))0x100384)(name, 0);
    if (file == 0) {
        return 0;
    }
    {
        (*(s32 (**)(s32, s32 *))0x100354)(file, info);
        (*(s32 (**)(s32, s32 *))0x100350)(file, &info[1]);
        data = (*(s32 (**)(s32))0x1017A8)(info[1] << 11);
        (*(s32 (**)(s32, s32, s32))0x10038C)(file, info[1], data);
        (*(void (**)(s32))0x100308)(file);
        (*(s32 (**)(char *))0x100300)(D_0023D4F0);
    }
    return data;
}

typedef struct  {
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
typedef struct  {
    f32 f[5];
} DebugScreen;
typedef struct  {
    u32 flags;
    DebugScreen screen;
    s32 unk18[5];
    f32 aspect;
} DebugDisplay;
typedef struct  {
    u32 flags;
    DebugScreen screen;
    f32 aspect;
} DebugDisplayMode;
typedef struct  {
    u8 pad0[0x64];
    s32 unk64;
} Model;
typedef struct  {
    u8 pad0[0x24];
    Model *model;
} Member;
extern DebugDisplayMode D_00236828[22];
extern s32 D_00236AAC;
extern u32 D_00236AB0;
extern u32 D_00236AB4;
extern s32 D_00239420;
extern s8 D_00239806;
extern s8 D_0023980E;
extern s32 D_00239890;
extern u8 D_00239DB8[];
extern DebugDisplay D_00239E28;
extern s32 D_002459E0;
extern s32 D_002459E4;
extern s32 D_002459E8;
extern s32 D_002459EC;
extern s32 D_002459F0;

Member *func_001CEE38(s32 index);
s32 func_001A15B8(void);
void func_0020D390(void);
void func_0020DC40(void);
void func_00213360(u8 *state);

void DebugDisplayModePage(void) {
    DebugScreen screen = D_00239E28.screen;
    f32 aspect = D_00239E28.aspect;
    s32 i;
    if (!(gFieldPad->held & 0x20008)) {
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x20) {
                D_00236AAC++;
            }
            if (gFieldPad->pressed & 0x10) {
                D_00236AAC--;
            }
            if (D_00236AAC >= 8) {
                D_00236AAC = 0;
            }
            if (D_00236AAC < 0) {
                D_00236AAC = 6;
            }
            switch (D_00236AAC) {
                case 0:
                    D_002459E0 = D_00236AB0 & 3;
                    if (gFieldPad->pressed & 0x40) {
                    if ((--D_002459E0) < 0) {
                        D_002459E0 = 1;
                    }
                }
                    if (gFieldPad->pressed & 0x80) {
                    if ((++D_002459E0) >= 2) {
                        D_002459E0 = 0;
                    }
                }
                    switch (D_002459E0) {
                    case 0:
                        D_00236AB0 &= ~3;
                        break;
                    case 1:
                        D_00236AB0 = (D_00236AB0 & (~3)) | 1;
                        break;
                }
                    break;
                case 1:
                    D_002459E4 = (D_00236AB0 & 0xC) >> 2;
                    if (gFieldPad->pressed & 0x40) {
                    if ((--D_002459E4) < 0) {
                        D_002459E4 = 2;
                    }
                }
                    if (gFieldPad->pressed & 0x80) {
                    if ((++D_002459E4) >= 3) {
                        D_002459E4 = 0;
                    }
                }
                    switch (D_002459E4) {
                    case 0:
                        D_00236AB0 &= ~0xC;
                        break;
                    case 1:
                        D_00236AB0 = (D_00236AB0 & (~0xC)) | 4;
                        break;
                    case 2:
                        if (D_00236AB0 & 0x20) {
                        D_00236AB0 = (D_00236AB0 & (~0xC)) | 8;
                    } else {
                        D_00236AB0 &= ~0xC;
                    }
                        break;
                }
                    break;
                case 2:
                    D_002459E8 = (D_00236AB0 & 0x10) >> 4;
                    if (gFieldPad->pressed & 0xC0) {
                    if (D_002459E8 == 0) {
                        D_002459E8 = 1;
                    } else {
                        D_002459E8 = 0;
                    }
                }
                    switch (D_002459E8) {
                    case 0:
                        D_00236AB0 &= ~0x10;
                        break;
                    case 1:
                        D_00236AB0 |= 0x10;
                        break;
                }
                    break;
                case 3:
                    D_002459EC = (D_00236AB0 & 0x20) >> 5;
                    if (gFieldPad->pressed & 0xC0) {
                    if (D_002459EC == 0) {
                        D_002459EC = 1;
                    } else {
                        D_002459EC = 0;
                    }
                }
                    switch (D_002459EC) {
                    case 0:
                        D_00236AB0 &= ~0x20;
                        if (D_00236AB0 & 8) {
                        D_00236AB0 &= ~8;
                    }
                        break;
                    case 1:
                        D_00236AB0 |= 0x20;
                        break;
                }
                    break;
                case 4:
                    D_002459F0 = (D_00236AB0 >> 16) & 1;
                    if (gFieldPad->pressed & 0xC0) {
                    if (D_002459F0 == 0) {
                        D_002459F0 = 1;
                    } else {
                        D_002459F0 = 0;
                    }
                }
                    switch (D_002459F0) {
                    case 0:
                        D_00236AB0 &= ~0x10000;
                        break;
                    case 1:
                        D_00236AB0 |= 0x10000;
                        break;
                }
                    break;
                case 5:
                    if (gFieldPad->pressed & 0x40) {
                    if ((--D_00239806) < 0) {
                        D_00239806 = 4;
                    }
                }
                    if (gFieldPad->pressed & 0x80) {
                    if ((++D_00239806) >= 5) {
                        D_00239806 = 0;
                    }
                }
                    break;
                case 6:
                    if (gFieldPad->pressed & 0xC0) {
                    (*((void (**)(void)) 0x100A50))();
                    (*((void (**)(void)) 0x100654))();
                    (*((void (**)(void)) 0x1008B0))();
                    (*((void (**)(u32, s32, s32)) 0x10043C))(D_00236AB0, 0, D_00239806);
                    (*((void (**)(s32, s32, s32, s32, s32)) 0x10072C))(0xFFFA0000, 0x10000, 0x2C000, 0x10000, 0x4000);
                    for (i = 0; i < 22; i++) {
                        if (D_00236828[i].flags == D_00236AB0) {
                            break;
                        }
                    }
                    aspect = D_00236828[i].aspect;
                    (*((void (**)(f32, f32)) 0x100950))(1.0f, aspect);
                    screen.f[2] = D_00236828[i].screen.f[2];
                    screen.f[1] = D_00236828[i].screen.f[1];
                    screen.f[3] = D_00236828[i].screen.f[3];
                    screen.f[4] = D_00236828[i].screen.f[4];
                    (*((void (**)(DebugScreen *)) 0x100A04))(&screen);
                    (*((void (**)(s32, s32)) 0x100724))(D_00239420, 0x30000);
                    (*((void (**)(s32, s32)) 0x100720))(D_00239890, 0x200);
                    (*((void (**)(s32, s32, s32)) 0x100714))(0, 0, 0);
                    (*((void (**)(char *)) 0x100300))(STR_0023D500);
                    for (i = 0; i < 10; i++) {
                        s32 handle = func_001CEE38(i)->model->unk64;
                        if (handle != 0) {
                            (*((void (**)(s32)) 0x10077C))(handle);
                        }
                    }
                    (*((void (**)(char *)) 0x100300))(STR_0023D508);
                    func_0020DC40();
                    func_0020D390();
                    func_001A15B8();
                    D_00239E28.aspect = aspect;
                    D_00239E28.screen = screen;
                    D_00239E28.flags = D_00236AB0;
                    D_00236AB4 = D_00236AB0;
                    func_00213360(D_00239DB8);
                    D_0023980E = 0xC;
                    if (D_00239E28.screen.f[1] == 640.0f) {
                        D_0023980E = 0xE;
                    }
                    if (D_00239E28.screen.f[2] == 480.0f) {
                        D_0023980E = 0xE;
                    }
                    if (D_00239E28.screen.f[2] == 240.0f) {
                        D_0023980E = 8;
                    }
                    if (D_00239E28.screen.f[1] == 320.0f) {
                        D_0023980E = 8;
                    }
                    if (D_00239E28.screen.f[1] == 1280.0f) {
                        D_0023980E = 0xE;
                    }
                    return;
                }
                    break;
            }
        }
    }
    (*((void (**)(f32, f32)) 0x100950))(1.0f, aspect);
    (*((void (**)(DebugScreen *)) 0x100A04))(&screen);
    (*((void (**)(u16)) 0x100830))(D_0023980E);
    (*((void (**)(u16)) 0x100830))(D_0023980E);
    (*((void (**)(s32, const char *)) 0x100818))(0xA0002, STR_0023D510);
    (*((void (**)(s32, const char *)) 0x100818))((D_00236AAC + 5) | 0x10000, STR_0023D520);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20005, STR_0023D528);
    if (!(D_00236AB0 & 3)) {
        (*((void (**)(s32, const char *)) 0x100818))(0x80005, STR_0023D530);
    } else {
        (*((void (**)(s32, const char *)) 0x100818))(0x80005, STR_0023D538);
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20006, STR_0023D540);
    if (!(D_00236AB0 & 0xC)) {
        if (D_00236AB0 & 0x20) {
            (*((void (**)(s32, const char *)) 0x100818))(0xD0006, STR_0023D550);
        } else {
            (*((void (**)(s32, const char *)) 0x100818))(0xD0006, STR_0023D560);
        }
    } else {
        if (D_00236AB0 & 8) {
            (*((void (**)(s32, const char *)) 0x100818))(0xD0006, STR_0023D560);
        }
        if (D_00236AB0 & 4) {
            (*((void (**)(s32, const char *)) 0x100818))(0xD0006, STR_0023D570);
        }
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20007, STR_0023D578);
    if (D_00236AB0 & 0x10) {
        (*((void (**)(s32, const char *)) 0x100818))(0xA0007, STR_0023D588);
    } else {
        (*((void (**)(s32, const char *)) 0x100818))(0xA0007, STR_0023D590);
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20008, STR_0023D598);
    if (D_00236AB0 & 0x20) {
        (*((void (**)(s32, const char *)) 0x100818))(0xA0008, STR_0023D5A8);
    } else {
        (*((void (**)(s32, const char *)) 0x100818))(0xA0008, STR_0023D5B0);
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20009, STR_0023D5B8);
    if (D_00236AB0 & 0x10000) {
        (*((void (**)(s32, const char *)) 0x100818))(0xF0009, STR_0023D5C8);
    } else {
        (*((void (**)(s32, const char *)) 0x100818))(0xF0009, STR_0023D5D0);
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000A, STR_0023D5D8, D_00239806);
    (*((void (**)(s32, const char *)) 0x100818))(0x2000B, STR_0023D5E8);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x1000E, STR_0023D5F8, D_00236AB0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x1000F, STR_0023D608, D_0023980E);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x10010, STR_0023D620, screen.f[1]);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x10011, STR_0023D638, screen.f[2]);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x10012, STR_0023D650, screen.f[3]);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x10013, STR_0023D668, screen.f[4]);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x10014, STR_0023D680, aspect);
    D_00239E28.aspect = aspect;
    D_00239E28.screen = screen;
}
