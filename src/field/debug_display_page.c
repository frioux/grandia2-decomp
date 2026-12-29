/*
 * The debug display mode page, and loading a file and finding a model for the
 * debug pages.
 */
#include "common.h"
#include "field_debug.h"
#include "field_party.h"
#include "slots.h"

/* bits of the display mode */
#define DISPLAY_VGA 0x3
#define DISPLAY_SCAN 0xC
#define DISPLAY_INTERLACE 0x4
#define DISPLAY_NI_TYPE_A 0x8
#define DISPLAY_WIDTH_640 0x10
#define DISPLAY_HEIGHT_480 0x20
#define DISPLAY_ANTIALIAS 0x10000

/* the Ninja library's screen */
typedef struct {
    f32 dist;
    f32 w;
    f32 h;
    f32 cx;
    f32 cy;
} DebugScreen;

typedef struct {
    u32 flags;
    DebugScreen screen;
    s32 pad18[5];
    f32 aspect;
} DebugDisplay;

typedef struct {
    u32 flags;
    DebugScreen screen;
    f32 aspect;
} DebugDisplayMode;

extern char gDebugLoadDirectory[];
extern char gDebugLoadReturnDirectory[];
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

s32 MenuTextReset(void);
void MapModelLoadTextures(void);
void FldObjLoadTextures(void);
void CamApply(u8 *state);
extern u8 *ChrTenantGetChecked(s32);
extern u8 *FldTreasureGet(s16);
extern u8 *FldObjGet(s32);

/* reads a whole file of the debug directory into new memory */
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
        gdFsGetFileSize(file, info);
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
        gdFsGetFileSize(file, info);
        gdFsGetFileSctSize(file, &info[1]);
        data = memAlloc(info[1] << 11);
        gdFsRead(file, info[1], data);
        gdFsClose(file);
        gdFsChangeDir(gDebugLoadReturnDirectory);
    }
    return data;
}

/* the DISPLAY MODE page: picks a video mode and restarts the display with it */
void DebugDisplayModePage(void) {
    DebugScreen screen = gFieldDisplay.screen;
    f32 aspect = gFieldDisplay.aspect;
    s32 i;

    if (!(gFieldPad->held & (PAD_START | PAD_TRIGGER_L))) {
      if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugDisplayCursor++;
        }
        if (gFieldPad->pressed & PAD_UP) {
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
            gDebugDisplayBits01 = gDebugDisplayFlags & DISPLAY_VGA;
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugDisplayBits01 < 0) {
                    gDebugDisplayBits01 = 1;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++gDebugDisplayBits01 >= 2) {
                    gDebugDisplayBits01 = 0;
                }
            }
            switch (gDebugDisplayBits01) {
            case 0:
                gDebugDisplayFlags &= ~DISPLAY_VGA;
                break;
            case 1:
                gDebugDisplayFlags = (gDebugDisplayFlags & ~DISPLAY_VGA) | 1;
                break;
            }
            break;
        case 1:
            gDebugDisplayBits23 = (gDebugDisplayFlags & DISPLAY_SCAN) >> 2;
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugDisplayBits23 < 0) {
                    gDebugDisplayBits23 = 2;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++gDebugDisplayBits23 >= 3) {
                    gDebugDisplayBits23 = 0;
                }
            }
            switch (gDebugDisplayBits23) {
            case 0:
                gDebugDisplayFlags &= ~DISPLAY_SCAN;
                break;
            case 1:
                gDebugDisplayFlags = (gDebugDisplayFlags & ~DISPLAY_SCAN) | DISPLAY_INTERLACE;
                break;
            case 2:
                if (gDebugDisplayFlags & DISPLAY_HEIGHT_480) {
                    gDebugDisplayFlags = (gDebugDisplayFlags & ~DISPLAY_SCAN) | DISPLAY_NI_TYPE_A;
                } else {
                    gDebugDisplayFlags &= ~DISPLAY_SCAN;
                }
                break;
            }
            break;
        case 2:
            gDebugDisplayBit4 = (gDebugDisplayFlags & DISPLAY_WIDTH_640) >> 4;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugDisplayBit4 == 0) {
                    gDebugDisplayBit4 = 1;
                } else {
                    gDebugDisplayBit4 = 0;
                }
            }
            switch (gDebugDisplayBit4) {
            case 0:
                gDebugDisplayFlags &= ~DISPLAY_WIDTH_640;
                break;
            case 1:
                gDebugDisplayFlags |= DISPLAY_WIDTH_640;
                break;
            }
            break;
        case 3:
            gDebugDisplayBit5 = (gDebugDisplayFlags & DISPLAY_HEIGHT_480) >> 5;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugDisplayBit5 == 0) {
                    gDebugDisplayBit5 = 1;
                } else {
                    gDebugDisplayBit5 = 0;
                }
            }
            switch (gDebugDisplayBit5) {
            case 0:
                gDebugDisplayFlags &= ~DISPLAY_HEIGHT_480;
                if (gDebugDisplayFlags & DISPLAY_NI_TYPE_A) {
                    gDebugDisplayFlags &= ~DISPLAY_NI_TYPE_A;
                }
                break;
            case 1:
                gDebugDisplayFlags |= DISPLAY_HEIGHT_480;
                break;
            }
            break;
        case 4:
            gDebugDisplayBit16 = (gDebugDisplayFlags >> 16) & 1;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugDisplayBit16 == 0) {
                    gDebugDisplayBit16 = 1;
                } else {
                    gDebugDisplayBit16 = 0;
                }
            }
            switch (gDebugDisplayBit16) {
            case 0:
                gDebugDisplayFlags &= ~DISPLAY_ANTIALIAS;
                break;
            case 1:
                gDebugDisplayFlags |= DISPLAY_ANTIALIAS;
                break;
            }
            break;
        case 5:
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugDisplayFrameCount < 0) {
                    gDebugDisplayFrameCount = 4;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++gDebugDisplayFrameCount >= 5) {
                    gDebugDisplayFrameCount = 0;
                }
            }
            break;
        case 6:
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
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
                screen.h = gDebugDisplayModes[i].screen.h;
                screen.w = gDebugDisplayModes[i].screen.w;
                screen.cx = gDebugDisplayModes[i].screen.cx;
                screen.cy = gDebugDisplayModes[i].screen.cy;
                njSetScreen(&screen);
                (*(void (**)(s32, s32))njInitTextureBufferSlot)(gFieldTextureBuffer, 0x30000);
                njInitTexture(gFieldTexList, 0x200);
                njInitPrint(0, 0, 0);
                (*(void (**)(char *))gdFsChangeDirSlot)(STR_0023D500);
                for (i = 0; i < 10; i++) {
                    s32 handle = PartyMemberGet(i)->model->texList;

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
                if (gFieldDisplay.screen.w == 640.0f) {
                    gDebugPrintSize = 0xE;
                }
                if (gFieldDisplay.screen.h == 480.0f) {
                    gDebugPrintSize = 0xE;
                }
                if (gFieldDisplay.screen.h == 240.0f) {
                    gDebugPrintSize = 8;
                }
                if (gFieldDisplay.screen.w == 320.0f) {
                    gDebugPrintSize = 8;
                }
                if (gFieldDisplay.screen.w == 1280.0f) {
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
    if (!(gDebugDisplayFlags & DISPLAY_VGA)) {
        njPrintC(0x80005, STR_0023D530);
    } else {
        njPrintC(0x80005, STR_0023D538);
    }
    njPrint(0x20006, STR_0023D540);
    if (!(gDebugDisplayFlags & DISPLAY_SCAN)) {
        if (gDebugDisplayFlags & DISPLAY_HEIGHT_480) {
            njPrintC(0xD0006, STR_0023D550);
        } else {
            njPrintC(0xD0006, STR_0023D560);
        }
    } else {
        if (gDebugDisplayFlags & DISPLAY_NI_TYPE_A) {
            njPrintC(0xD0006, STR_0023D560);
        }
        if (gDebugDisplayFlags & DISPLAY_INTERLACE) {
            njPrintC(0xD0006, STR_0023D570);
        }
    }
    njPrint(0x20007, STR_0023D578);
    if (gDebugDisplayFlags & DISPLAY_WIDTH_640) {
        njPrintC(0xA0007, STR_0023D588);
    } else {
        njPrintC(0xA0007, STR_0023D590);
    }
    njPrint(0x20008, STR_0023D598);
    if (gDebugDisplayFlags & DISPLAY_HEIGHT_480) {
        njPrintC(0xA0008, STR_0023D5A8);
    } else {
        njPrintC(0xA0008, STR_0023D5B0);
    }
    njPrint(0x20009, STR_0023D5B8);
    if (gDebugDisplayFlags & DISPLAY_ANTIALIAS) {
        njPrintC(0xF0009, STR_0023D5C8);
    } else {
        njPrintC(0xF0009, STR_0023D5D0);
    }
    njPrint(0x2000A, STR_0023D5D8, gDebugDisplayFrameCount);
    njPrintC(0x2000B, STR_0023D5E8);
    njPrint(0x1000E, STR_0023D5F8, gDebugDisplayFlags);
    njPrint(0x1000F, STR_0023D608, gDebugPrintSize);
    njPrint(0x10010, STR_0023D620, screen.w);
    njPrint(0x10011, STR_0023D638, screen.h);
    njPrint(0x10012, STR_0023D650, screen.cx);
    njPrint(0x10013, STR_0023D668, screen.cy);
    njPrint(0x10014, STR_0023D680, aspect);
    gFieldDisplay.aspect = aspect;
    gFieldDisplay.screen = screen;
}

/* the model of a character, object or effect, by kind and number */
u8 *DebugFindModel(s32 kind, s32 id) {
    u8 *model;
    u8 *owner;

    switch (kind) {
    case 0:
        owner = PartyGetMemberById(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0x24);
        }
        break;
    case 1:
        owner = ChrTenantGetChecked(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0xC);
        }
        break;
    case 2:
        model = FldObjGet(id);
        break;
    case 3:
        owner = FldTreasureGet(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0x10);
        }
        break;
    }
    return model;
}
