#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern char gDebugLoadDirectory[];
extern char gDebugLoadReturnDirectory[];

s32 DebugLoadFile(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    gdFsChangeDir(gDebugLoadDirectory);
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
        gdFsChangeDir(gDebugLoadReturnDirectory);
    }
    return data;
}

s32 DebugLoadFileB(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    gdFsChangeDir(gDebugLoadDirectory);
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
        gdFsChangeDir(gDebugLoadReturnDirectory);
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

extern DebugDisplayMode gDebugDisplayModes[22];
extern s32 gDebugDisplayCursor;
extern u32 gDebugDisplayFlags;
extern u32 gDebugDisplayFlagsApplied;
extern s32 gFieldTextureBuffer;
extern s8 gDebugDisplayFrameCount;
extern s8 gDebugPrintSize;
extern s32 gFieldTexList;
extern u8 camField[];
extern DebugDisplay gFieldDisplay;
extern s32 gDebugDisplayBits01;
extern s32 gDebugDisplayBits23;
extern s32 gDebugDisplayBit4;
extern s32 gDebugDisplayBit5;
extern s32 gDebugDisplayBit16;

Member *PartyMemberGet(s32 index);
s32 MenuTextReset(void);
void MapModelLoadTextures(void);
void FldObjLoadTextures(void);
void CamApply(u8 *state);

void DebugDisplayModePage(void) {
    DebugScreen screen = gFieldDisplay.screen;
    f32 aspect = gFieldDisplay.aspect;
    s32 i;

    if (!(gFieldPad->held & 0x20008)) {
      if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x20) {
            gDebugDisplayCursor++;
        }
        if (gFieldPad->pressed & 0x10) {
            gDebugDisplayCursor--;
        }
        if (gDebugDisplayCursor >= 8) {
            gDebugDisplayCursor = 0;
        }
        if (gDebugDisplayCursor < 0) {
            gDebugDisplayCursor = 6;
        }
        switch (gDebugDisplayCursor) {
        case 0:
            gDebugDisplayBits01 = gDebugDisplayFlags & 3;
            if (gFieldPad->pressed & 0x40) {
                if (--gDebugDisplayBits01 < 0) {
                    gDebugDisplayBits01 = 1;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++gDebugDisplayBits01 >= 2) {
                    gDebugDisplayBits01 = 0;
                }
            }
            switch (gDebugDisplayBits01) {
            case 0:
                gDebugDisplayFlags &= ~3;
                break;
            case 1:
                gDebugDisplayFlags = (gDebugDisplayFlags & ~3) | 1;
                break;
            }
            break;
        case 1:
            gDebugDisplayBits23 = (gDebugDisplayFlags & 0xC) >> 2;
            if (gFieldPad->pressed & 0x40) {
                if (--gDebugDisplayBits23 < 0) {
                    gDebugDisplayBits23 = 2;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++gDebugDisplayBits23 >= 3) {
                    gDebugDisplayBits23 = 0;
                }
            }
            switch (gDebugDisplayBits23) {
            case 0:
                gDebugDisplayFlags &= ~0xC;
                break;
            case 1:
                gDebugDisplayFlags = (gDebugDisplayFlags & ~0xC) | 4;
                break;
            case 2:
                if (gDebugDisplayFlags & 0x20) {
                    gDebugDisplayFlags = (gDebugDisplayFlags & ~0xC) | 8;
                } else {
                    gDebugDisplayFlags &= ~0xC;
                }
                break;
            }
            break;
        case 2:
            gDebugDisplayBit4 = (gDebugDisplayFlags & 0x10) >> 4;
            if (gFieldPad->pressed & 0xC0) {
                if (gDebugDisplayBit4 == 0) {
                    gDebugDisplayBit4 = 1;
                } else {
                    gDebugDisplayBit4 = 0;
                }
            }
            switch (gDebugDisplayBit4) {
            case 0:
                gDebugDisplayFlags &= ~0x10;
                break;
            case 1:
                gDebugDisplayFlags |= 0x10;
                break;
            }
            break;
        case 3:
            gDebugDisplayBit5 = (gDebugDisplayFlags & 0x20) >> 5;
            if (gFieldPad->pressed & 0xC0) {
                if (gDebugDisplayBit5 == 0) {
                    gDebugDisplayBit5 = 1;
                } else {
                    gDebugDisplayBit5 = 0;
                }
            }
            switch (gDebugDisplayBit5) {
            case 0:
                gDebugDisplayFlags &= ~0x20;
                if (gDebugDisplayFlags & 8) {
                    gDebugDisplayFlags &= ~8;
                }
                break;
            case 1:
                gDebugDisplayFlags |= 0x20;
                break;
            }
            break;
        case 4:
            gDebugDisplayBit16 = (gDebugDisplayFlags >> 16) & 1;
            if (gFieldPad->pressed & 0xC0) {
                if (gDebugDisplayBit16 == 0) {
                    gDebugDisplayBit16 = 1;
                } else {
                    gDebugDisplayBit16 = 0;
                }
            }
            switch (gDebugDisplayBit16) {
            case 0:
                gDebugDisplayFlags &= ~0x10000;
                break;
            case 1:
                gDebugDisplayFlags |= 0x10000;
                break;
            }
            break;
        case 5:
            if (gFieldPad->pressed & 0x40) {
                if (--gDebugDisplayFrameCount < 0) {
                    gDebugDisplayFrameCount = 4;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++gDebugDisplayFrameCount >= 5) {
                    gDebugDisplayFrameCount = 0;
                }
            }
            break;
        case 6:
            if (gFieldPad->pressed & 0xC0) {
                njStopDisplay();
                func_00258FB8();
                njReleaseTextureAll();
                (*(void (**)(u32, s32, s32))njChangeSystemSlot)(gDebugDisplayFlags, 0, gDebugDisplayFrameCount);
                njInitVertexBuffer(0xFFFA0000, 0x10000, 0x2C000, 0x10000, 0x4000);
                for (i = 0; i < 22; i++) {
                    if (gDebugDisplayModes[i].flags == gDebugDisplayFlags) {
                        break;
                    }
                }
                aspect = gDebugDisplayModes[i].aspect;
                njSetAspect(1.0f, aspect);
                screen.f[2] = gDebugDisplayModes[i].screen.f[2];
                screen.f[1] = gDebugDisplayModes[i].screen.f[1];
                screen.f[3] = gDebugDisplayModes[i].screen.f[3];
                screen.f[4] = gDebugDisplayModes[i].screen.f[4];
                njSetScreen(&screen);
                (*(void (**)(s32, s32))njInitTextureBufferSlot)(gFieldTextureBuffer, 0x30000);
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
                MapModelLoadTextures();
                MenuTextReset();
                gFieldDisplay.aspect = aspect;
                gFieldDisplay.screen = screen;
                gFieldDisplay.flags = gDebugDisplayFlags;
                gDebugDisplayFlagsApplied = gDebugDisplayFlags;
                CamApply(camField);
                gDebugPrintSize = 0xC;
                if (gFieldDisplay.screen.f[1] == 640.0f) {
                    gDebugPrintSize = 0xE;
                }
                if (gFieldDisplay.screen.f[2] == 480.0f) {
                    gDebugPrintSize = 0xE;
                }
                if (gFieldDisplay.screen.f[2] == 240.0f) {
                    gDebugPrintSize = 8;
                }
                if (gFieldDisplay.screen.f[1] == 320.0f) {
                    gDebugPrintSize = 8;
                }
                if (gFieldDisplay.screen.f[1] == 1280.0f) {
                    gDebugPrintSize = 0xE;
                }
                return;
            }
            break;
        }
    }
    }
    njSetAspect(1.0f, aspect);
    njSetScreen(&screen);
    njPrintSize(gDebugPrintSize);
    njPrintSize(gDebugPrintSize);
    njPrintC(0xA0002, STR_0023D510);
    njPrintC((gDebugDisplayCursor + 5) | 0x10000, STR_0023D520);
    njPrint(0x20005, STR_0023D528);
    if (!(gDebugDisplayFlags & 3)) {
        njPrintC(0x80005, STR_0023D530);
    } else {
        njPrintC(0x80005, STR_0023D538);
    }
    njPrint(0x20006, STR_0023D540);
    if (!(gDebugDisplayFlags & 0xC)) {
        if (gDebugDisplayFlags & 0x20) {
            njPrintC(0xD0006, STR_0023D550);
        } else {
            njPrintC(0xD0006, STR_0023D560);
        }
    } else {
        if (gDebugDisplayFlags & 8) {
            njPrintC(0xD0006, STR_0023D560);
        }
        if (gDebugDisplayFlags & 4) {
            njPrintC(0xD0006, STR_0023D570);
        }
    }
    njPrint(0x20007, STR_0023D578);
    if (gDebugDisplayFlags & 0x10) {
        njPrintC(0xA0007, STR_0023D588);
    } else {
        njPrintC(0xA0007, STR_0023D590);
    }
    njPrint(0x20008, STR_0023D598);
    if (gDebugDisplayFlags & 0x20) {
        njPrintC(0xA0008, STR_0023D5A8);
    } else {
        njPrintC(0xA0008, STR_0023D5B0);
    }
    njPrint(0x20009, STR_0023D5B8);
    if (gDebugDisplayFlags & 0x10000) {
        njPrintC(0xF0009, STR_0023D5C8);
    } else {
        njPrintC(0xF0009, STR_0023D5D0);
    }
    njPrint(0x2000A, STR_0023D5D8, gDebugDisplayFrameCount);
    njPrintC(0x2000B, STR_0023D5E8);
    njPrint(0x1000E, STR_0023D5F8, gDebugDisplayFlags);
    njPrint(0x1000F, STR_0023D608, gDebugPrintSize);
    njPrint(0x10010, STR_0023D620, screen.f[1]);
    njPrint(0x10011, STR_0023D638, screen.f[2]);
    njPrint(0x10012, STR_0023D650, screen.f[3]);
    njPrint(0x10013, STR_0023D668, screen.f[4]);
    njPrint(0x10014, STR_0023D680, aspect);
    gFieldDisplay.aspect = aspect;
    gFieldDisplay.screen = screen;
}
