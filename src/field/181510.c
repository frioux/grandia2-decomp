#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern char D_0023D4E0[];
extern char D_0023D4F0[];

s32 DebugLoadFile(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    gdFsChangeDir(D_0023D4E0);
    file = (*(s32 (**)(char *, s32))gdFsOpenSlot)(name, 0);
    if (file == 0) {
        return 0;
    }
    {
        (*(s32 (**)(s32, s32 *))gdFsGetFileSizeSlot)(file, info);
        gdFsGetFileSctSize(file, &info[1]);
        data = memAlloc(info[1] << 11);
        gdFsRead(file, info[1], data);
        gdFsClose(file);
        gdFsChangeDir(D_0023D4F0);
    }
    return data;
}

s32 DebugLoadFileB(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    gdFsChangeDir(D_0023D4E0);
    file = (*(s32 (**)(char *, s32))gdFsOpenSlot)(name, 0);
    if (file == 0) {
        return 0;
    }
    {
        (*(s32 (**)(s32, s32 *))gdFsGetFileSizeSlot)(file, info);
        gdFsGetFileSctSize(file, &info[1]);
        data = memAlloc(info[1] << 11);
        gdFsRead(file, info[1], data);
        gdFsClose(file);
        gdFsChangeDir(D_0023D4F0);
    }
    return data;
}

typedef struct {
    f32 f[5];
} DebugScreen;

typedef struct {
    u32 flags;
    DebugScreen screen;
    s32 unk18[5];
    f32 aspect;
} DebugDisplay;

typedef struct {
    u32 flags;
    DebugScreen screen;
    f32 aspect;
} DebugDisplayMode;

typedef struct {
    u8 pad0[0x64];
    s32 unk64;
} Model;

typedef struct {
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
extern s32 gFieldTexList;
extern u8 camField[];
extern DebugDisplay D_00239E28;
extern s32 D_002459E0;
extern s32 D_002459E4;
extern s32 D_002459E8;
extern s32 D_002459EC;
extern s32 D_002459F0;

Member *PartyMemberGet(s32 index);
s32 MenuTextReset(void);
void func_0020D390(void);
void FldObjLoadTextures(void);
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
                if (--D_002459E0 < 0) {
                    D_002459E0 = 1;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++D_002459E0 >= 2) {
                    D_002459E0 = 0;
                }
            }
            switch (D_002459E0) {
            case 0:
                D_00236AB0 &= ~3;
                break;
            case 1:
                D_00236AB0 = (D_00236AB0 & ~3) | 1;
                break;
            }
            break;
        case 1:
            D_002459E4 = (D_00236AB0 & 0xC) >> 2;
            if (gFieldPad->pressed & 0x40) {
                if (--D_002459E4 < 0) {
                    D_002459E4 = 2;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++D_002459E4 >= 3) {
                    D_002459E4 = 0;
                }
            }
            switch (D_002459E4) {
            case 0:
                D_00236AB0 &= ~0xC;
                break;
            case 1:
                D_00236AB0 = (D_00236AB0 & ~0xC) | 4;
                break;
            case 2:
                if (D_00236AB0 & 0x20) {
                    D_00236AB0 = (D_00236AB0 & ~0xC) | 8;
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
                if (--D_00239806 < 0) {
                    D_00239806 = 4;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++D_00239806 >= 5) {
                    D_00239806 = 0;
                }
            }
            break;
        case 6:
            if (gFieldPad->pressed & 0xC0) {
                njStopDisplay();
                func_00258FB8();
                njReleaseTextureAll();
                (*(void (**)(u32, s32, s32))njChangeSystemSlot)(D_00236AB0, 0, D_00239806);
                njInitVertexBuffer(0xFFFA0000, 0x10000, 0x2C000, 0x10000, 0x4000);
                for (i = 0; i < 22; i++) {
                    if (D_00236828[i].flags == D_00236AB0) {
                        break;
                    }
                }
                aspect = D_00236828[i].aspect;
                njSetAspect(1.0f, aspect);
                screen.f[2] = D_00236828[i].screen.f[2];
                screen.f[1] = D_00236828[i].screen.f[1];
                screen.f[3] = D_00236828[i].screen.f[3];
                screen.f[4] = D_00236828[i].screen.f[4];
                njSetScreen(&screen);
                (*(void (**)(s32, s32))njInitTextureBufferSlot)(D_00239420, 0x30000);
                njInitTexture(gFieldTexList, 0x200);
                njInitPrint(0, 0, 0);
                (*(void (**)(char *))gdFsChangeDirSlot)(STR_0023D500);
                for (i = 0; i < 10; i++) {
                    s32 handle = PartyMemberGet(i)->model->unk64;

                    if (handle != 0) {
                        (*(void (**)(s32))njLoadTextureSlot)(handle);
                    }
                }
                (*(void (**)(char *))gdFsChangeDirSlot)(STR_0023D508);
                FldObjLoadTextures();
                func_0020D390();
                MenuTextReset();
                D_00239E28.aspect = aspect;
                D_00239E28.screen = screen;
                D_00239E28.flags = D_00236AB0;
                D_00236AB4 = D_00236AB0;
                func_00213360(camField);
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
    njSetAspect(1.0f, aspect);
    njSetScreen(&screen);
    njPrintSize(D_0023980E);
    njPrintSize(D_0023980E);
    njPrintC(0xA0002, STR_0023D510);
    njPrintC((D_00236AAC + 5) | 0x10000, STR_0023D520);
    njPrint(0x20005, STR_0023D528);
    if (!(D_00236AB0 & 3)) {
        njPrintC(0x80005, STR_0023D530);
    } else {
        njPrintC(0x80005, STR_0023D538);
    }
    njPrint(0x20006, STR_0023D540);
    if (!(D_00236AB0 & 0xC)) {
        if (D_00236AB0 & 0x20) {
            njPrintC(0xD0006, STR_0023D550);
        } else {
            njPrintC(0xD0006, STR_0023D560);
        }
    } else {
        if (D_00236AB0 & 8) {
            njPrintC(0xD0006, STR_0023D560);
        }
        if (D_00236AB0 & 4) {
            njPrintC(0xD0006, STR_0023D570);
        }
    }
    njPrint(0x20007, STR_0023D578);
    if (D_00236AB0 & 0x10) {
        njPrintC(0xA0007, STR_0023D588);
    } else {
        njPrintC(0xA0007, STR_0023D590);
    }
    njPrint(0x20008, STR_0023D598);
    if (D_00236AB0 & 0x20) {
        njPrintC(0xA0008, STR_0023D5A8);
    } else {
        njPrintC(0xA0008, STR_0023D5B0);
    }
    njPrint(0x20009, STR_0023D5B8);
    if (D_00236AB0 & 0x10000) {
        njPrintC(0xF0009, STR_0023D5C8);
    } else {
        njPrintC(0xF0009, STR_0023D5D0);
    }
    njPrint(0x2000A, STR_0023D5D8, D_00239806);
    njPrintC(0x2000B, STR_0023D5E8);
    njPrint(0x1000E, STR_0023D5F8, D_00236AB0);
    njPrint(0x1000F, STR_0023D608, D_0023980E);
    njPrint(0x10010, STR_0023D620, screen.f[1]);
    njPrint(0x10011, STR_0023D638, screen.f[2]);
    njPrint(0x10012, STR_0023D650, screen.f[3]);
    njPrint(0x10013, STR_0023D668, screen.f[4]);
    njPrint(0x10014, STR_0023D680, aspect);
    D_00239E28.aspect = aspect;
    D_00239E28.screen = screen;
}
