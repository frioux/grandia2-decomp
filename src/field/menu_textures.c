/*
 * Loading the menu's textures, palettes and labels, and fading the screen.
 */
#include "common.h"
#include "njs_tex.h"
#include "slots.h"
#include "field_draw.h"
#include "field_text.h"

#define FileSectors(f) ((*(s32(**)(s32)) afsGetSectorsSlot)(f))
#define FileClose(f) ((*(void (**)(s32)) afsCloseSlot)(f))
#define TextureLoad(t, pixels, format, w, h)                                                                 \
    ((*(void (**)(NJS_TEXINFO *, void *, s32, s32, s32)) njSetTextureInfoSlot)(t, pixels, format, w, h))
#define TextureSetName(s, t, id, scale)                                                                      \
    ((*(void (**)(NJS_TEXNAME *, NJS_TEXINFO *, s32, s32)) njSetTextureNameSlot)(s, t, id, scale))
#define sysMemset (*(void *(**)(void *, s32, s32))memsetSlot)

typedef struct {
    u8 pad0[8];
    s32 errors[3];
} Status;

typedef struct  {
    u32 *colours;
    s32 unk4;
    u16 unk8;
    u16 count;
} Palette;

typedef struct {
    u8 id[0x15];
} Table;

extern s32 gFieldTexList;
extern u8 *gSaveData;
extern struct NJS_TEXLIST gMsgTexList;
extern struct NJS_TEXLIST gMenuTexList;
extern NJS_TEXNAME gMsgTexNames[];
extern NJS_TEXNAME gMenuTexNames[];
extern u8 *gFieldWorkBuffer;
extern s32 gTextWork; /* texture of the menu parts */
extern NJS_TEXINFO *gTextTexInfo;
extern struct NJS_TEXLIST gTextTexList;
extern NJS_TEXNAME gTextTexEntries[];
extern NJS_TEXNAME gMenuStatusTexNames[];
extern NJS_TEXNAME gMenuStatusValueTexNames[];
extern NJS_TEXNAME gMenuShopStatusTexNames[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u8 *gMsgFaceData;
extern struct NJS_TEXLIST msgFaceTexList;
extern NJS_TEXNAME gMsgFaceTexNames[];
extern Table gMenuFileIdTable; /* which file each value of `which` loads */
extern u8 *gSaveMenuSetPtr;
extern u8 gMenuLoadedSet;
extern s8 gMenuLoadStep;
extern s32 gFieldMenuDir;
extern s32 gMenuReadRequests;
u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern struct NJS_TEXLIST gMenuHeadingTexList;
extern NJS_TEXNAME gMenuHeadingTexNames[];
extern s32 gMenuHeadingTexts[];
extern u16 gMenuPage;
extern struct NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXNAME gMenuTextTexNames[];
extern s32 gMenuNoHelpText;

void *FieldHeapAlloc(s32 size);
void FieldHeapFree(void *p);
extern void *FieldAfsOpenRetry(s32 partition, s32 file);
extern void FieldAfsReadStart(void *file, s32 sectors, void *buffer);
extern s32 FieldAfsGetState(void *file);
void TextFill(s32 texture, s32 value, s32 size);
extern void MenuBuildPartyOrder(void);
void MenuFreeTextures(s32 mask);
void *FieldReadData(s32 read);
s32 FieldReadFree(s32 read);
s32 FieldReadSectors(s32 read);
s32 FieldReadState(s32 read);
void TextDrawSjisProportional(s32 text, struct NJS_TEXLIST *window, s32 line, s32 flags);
void MenuBackgroundInit(s32 arg);
void FadeGet(f32 *color, f32 *rate);
void FadeSet(s32 color, f32 rate);
void FldMoveCmdFadeLevel(s32 code, f32 value);
s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
void TextDrawLine(TextRender *render);

s32 MenuLoadTexture(struct NJS_TEXLIST *texList);
void MenuLoadFaceTextures(s32);

/* loads a texture list, trying up to eleven times; -1 on an error */
s32 MenuLoadTexture(struct NJS_TEXLIST *texList) {
    Status *status = (*(Status * (**)(void))njGetTextureLoadStatusSlot)();
    s32 tries = 0;
    s32 result;

    while (1) {
        result = njLoadTexture((s32)texList);
        if (status->errors[0] != 0) {
            return -1;
        }
        if (status->errors[1] != 0) {
            return -1;
        }
        if (status->errors[2] != 0) {
            return -1;
        }
        tries++;
        if (result != -1 || tries >= 0xB) {
            break;
        }
    }
    njGarbageTexture(gFieldTexList, 0x200);
    return result;
}

void MenuLoadItemTextures(void) {
    void *buffer[8];
    NJS_TEXINFO texture[8];
    s32 i;
    s32 file;
    s32 sectors;
    u8 *p;
    s32 format;
    s32 width;
    s32 height;
    for (i = 0; i < 4; i++) {
        file = FieldAfsOpenRetry(0xA1, i + 2);
        sectors = FileSectors(file);
        buffer[i] = FieldHeapAlloc(sectors << 11);
        FieldAfsReadStart(file, sectors, buffer[i]);
        while (FieldAfsGetState(file) != 3) {
        }
        FileClose(file);
        p = buffer[i];
        p += 0x18;
        format = *(s32 *) p;
        p += 4;
        width = *(s16 *) p;
        p += 2;
        height = *(s16 *) p;
        p += 2;
        TextureLoad(&texture[i], p, format | 0x8000, width, height);
        TextureSetName(&gMsgTexNames[i], &texture[i], 0x88000000 + i, 0x40800000);
    }
    gMsgTexList.textures = gMsgTexNames;
    gMsgTexList.nbTexture = 4;
    MenuLoadTexture(&gMsgTexList);
    for (i = 0; i < 4; i++) {
        FieldHeapFree(buffer[i]);
    }
    if ((gSaveData[0x53E] & 0xF) != 2) {
        for (i = 0; i < 5; i++) {
            file = FieldAfsOpenRetry(0xA1, i + 6);
            sectors = FileSectors(file);
            buffer[i] = FieldHeapAlloc(sectors << 11);
            FieldAfsReadStart(file, sectors, buffer[i]);
            while (FieldAfsGetState(file) != 3) {
            }
            FileClose(file);
            p = buffer[i];
            p += 0x18;
            format = *(s32 *) p;
            p += 4;
            width = *(s16 *) p;
            p += 2;
            height = *(s16 *) p;
            p += 2;
            TextureLoad(&texture[i], p, format | 0x8000, width, height);
            TextureSetName(&gMenuTexNames[i], &texture[i], 0x89000000 + i, 0x40800000);
        }
        gMenuTexList.textures = gMenuTexNames;
        gMenuTexList.nbTexture = 5;
        MenuLoadTexture(&gMenuTexList);
        for (i = 0; i < 5; i++) {
            FieldHeapFree(buffer[i]);
        }
    }
}

/* loads the two palettes, and a copy of the first at a quarter of its colour */
void MenuLoadPalettes(void) {
    Palette palette;
    s32 i;
    (*((void (**)(s32)) njSetPaletteModeSlot))(6);
    if ((gSaveData[0x53E] & 0xF) != 2) {
        for (i = 0; i < 2; i++) {
            u8 *buffer = gFieldWorkBuffer;
            s32 file = FieldAfsOpenRetry(0xA1, i);
            FieldAfsReadStart(file, (*((s32 (**)(s32)) afsGetSectorsSlot))(file), buffer);
            while (FieldAfsGetState(file) != 3) {
            }
            (*((void (**)(s32)) afsCloseSlot))(file);
            buffer += 0xE;
            palette.count = *((u16 *) buffer);
            buffer += 2;
            palette.colours = (u32 *) buffer;
            (*((void (**)(s32, s16, u32 *)) njSetPaletteDataSlot))(i << 8, palette.count, palette.colours);
            if (i == 0) {
                s32 j;
                u16 count = palette.count;
                for (j = 0; j < 256; j++) {
                    u32 c = palette.colours[j];
                    palette.colours[j] = (((c & 0xFF000000) | (((c & 0xFF0000) >> 2) & 0xFF0000)) + ((c >> 2) & 0x3F00)) + ((c & 0xFF) >> 2);
                }
                (*((void (**)(s32, s16, u32 *)) njSetPaletteDataSlot))(0x200, palette.count, palette.colours);
            }
        }
        njSetPaletteBankNumG(0x89000001, 0);
        njSetPaletteBankNumG(0x89000002, 0);
        njSetPaletteBankNumG(0x89000003, 0);
        njSetPaletteBankNumG(0x89000004, 0);
    }
    njSetPaletteBankNumG(0x88000000, 0x10);
    njSetPaletteBankNumG(0x88000001, 0x10);
    njSetPaletteBankNumG(0x88000002, 0);
}

static inline s32 button_offset1(s32 i) {
    return i + 4;
}

static inline s32 button_offset2(s32 i) {
    return i + 6;
}

/* makes the status textures: four wide, two small and four narrow ones */
void MenuSetupStatusLabels(void) {
    s32 i;

    TextFill(gTextWork, 0, 0x20000);
    for (i = 0; i < 4; i++) {
        njSetTextureInfo(gTextTexInfo + i, gTextWork, MENU_TEXFMT, 0x200, 0x80);
        njSetTextureName(&gTextTexEntries[i], gTextTexInfo + i, 0x88100000 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + button_offset1(i), gTextWork, MENU_TEXFMT, 0x100, 0x20);
        njSetTextureName(&gMenuStatusTexNames[i], gTextTexInfo + button_offset1(i), 0x88100004 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 4; i++) {
        njSetTextureInfo(gTextTexInfo + button_offset2(i), gTextWork, MENU_TEXFMT, 0x20, 0x80);
        njSetTextureName(&gMenuStatusValueTexNames[i], gTextTexInfo + button_offset2(i), 0x88100006 + i, TEXATTR_MEMORY);
    }
    gTextTexList.textures = gTextTexEntries;
    gTextTexList.nbTexture = 0xA;
    MenuLoadTexture(&gTextTexList);
    NO_TAIL_CALL();
}

static inline s32 button_offset(s32 i) {
    return i + 2;
}

void MenuSetupShopLabels(void) {
    s32 i;

    TextFill(gTextWork, 0, 0x20000);
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + i, gTextWork, MENU_TEXFMT, 0x200, 0x80);
        njSetTextureName(&gTextTexEntries[i], gTextTexInfo + i, 0x88100000 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + button_offset(i), gTextWork, MENU_TEXFMT, 0x20, 0x80);
        njSetTextureName(&gMenuShopStatusTexNames[i], gTextTexInfo + button_offset(i), 0x88100002 + i, TEXATTR_MEMORY);
    }
    do { /* matching quirk */
        gTextTexList.textures = gTextTexEntries;
        gTextTexList.nbTexture = 4;
        MenuLoadTexture(&gTextTexList);
    } while (0);
}

/*
 * Loads the pictures of the party's faces. Kind 0: one each, 1: two each, 2:
 * all of the file.
 */
void MenuLoadFaceTextures(s32 kind) {
    s32 total;
    NJS_TEXINFO textures[8];
    s32 count;
    s32 used;
    u8 *p;
    s32 one;
    s32 i;
    s32 size;
    s32 attr;
    s32 width;
    NJS_TEXNAME *name;
    s32 height;
    MenuBuildPartyOrder();
    switch (kind) {
    case 0:
        count = 6;
        break;
    case 1:
        count = 8;
        break;
    case 2:
        count = 7;
        break;
    }
    if (gMenuMemberCount < count) {
        for (i = gMenuMemberCount; i < count; i++) {
            gMenuMembers[i] = gMenuMembers[i - 1] + 1;
            gMenuMemberStates[i] = gMenuMemberStates[i - 1] + 1;
        }
    }
    used = 0;
    MenuFreeTextures(4);
    p = gMsgFaceData;
    p += 4;
    p += *(s32 *) p + 4;
    if (kind != 2) {
        for (i = 0; i < 0x30; i++) {
            p += 4;
            size = *((s32 *) p);
            if ((gMenuMemberStates[used] * 2) == i) {
                p += 4;
                attr = *((s32 *) p);
                p += 4;
                width = *((s16 *) p);
                p += 2;
                height = *((s16 *) p);
                p += 2;
                TextureLoad(&textures[used], p, attr | 0x8000, width, height);
                name = &gMsgFaceTexNames[used];
                p += size - 8;
                TextureSetName(name, &textures[used], 0x8B000000 + used, 0x40800000);

                one = 1; /* matching quirk */
                if (kind == 1) {
                    p += 8;
                    attr = *((s32 *) p);
                    p += 4;
                    width = *((s16 *) p);
                    p += 2;
                    height = *((s16 *) p);
                    i++;
                    p += 2;
                    TextureLoad(&textures[used + 4], p, attr | 0x8000, width, height);
                    p += size - 8;

                    TextureSetName(&gMsgFaceTexNames[used + 4], &textures[used + 4], 0x8B000004 + used, 0x40800000);
                }
                used++;
                if (gMenuMemberStates[used - 1] >= 5) {
                    i = 0;
                    p = gMsgFaceData;
                    p += 4;
                    p += *(s32 *) p + 4;
                    p += 4;
                    size = *((s32 *) p);
                    p += size + 4;
                }
            } else {
                p += size + 4;
            }
            if ((kind == 0) && (used >= count)) {
                break;
            }

            if ((kind == one) && ((used * 2) >= count)) {

                break;
            }
        }
    } else {
        for (i = 0; i < 7; i++) {
            p += 4;
            size = *((s32 *) p);
            p += 4;
            attr = *((s32 *) p);
            p += 4;
            width = *((s16 *) p);
            p += 2;
            height = *((s16 *) p);
            p += 2;
            TextureLoad(&textures[used], p, attr | 0x8000, width, height);
            TextureSetName(&gMsgFaceTexNames[used], &textures[used], 0x8B000000 + used, 0x40800000);
            used++;
            p += size - 8;
        }
    }
    msgFaceTexList.textures = gMsgFaceTexNames;

    msgFaceTexList.nbTexture = count;
    MenuLoadTexture(&msgFaceTexList);
}

/* Loads and builds the menu's resources for `which` over several frames,
 * returning 1 when there is nothing left to do. */
s32 MenuLoadResources(u8 which) {
    u8 unused[0x570];
    Table table = gMenuFileIdTable;
    s32 i;
    s32 read;

    switch (gMenuLoadStep) {
    case 0:
        gdFsSetDir(gFieldMenuDir);
        if (gMenuLoadedSet == 0) {
            gMenuLoadedSet = 1;
            *gSaveMenuSetPtr = 1;
            which = 1;
        } else if ((gSaveData[0x53E] & 0xF) == 2) {
            gMenuLoadedSet = which;
        } else if (gMenuLoadedSet != which) {
            gMenuLoadedSet = which;
        } else {
            return 1;
        }
        MenuFreeTextures(4);
        i = 0;
        while (which != table.id[i]) {
            i++;
        }
        read = FieldReadStart(0xA2, i, FieldHeapAlloc);
        gMenuReadRequests = read;
        gMenuLoadStep++;
        break;
    case 1:
        read = gMenuReadRequests;
        if (FieldReadState(read) == 2) {
            s32 sectors = FieldReadSectors(read);
            void *data = FieldReadData(read);

            njMemCopy32(gMsgFaceData, data, (sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(read);
            gMenuLoadStep++;
        }
        break;
    case 2:
        if (which != 0x63) {
            MenuLoadFaceTextures(0);
        } else {
            MenuLoadFaceTextures(2);
        }
        gMenuLoadStep++;
        break;
    }
    if (gMenuLoadStep == 3) {
        gMenuLoadStep = 0;
        return 1;
    }
    return 0;
}

/* makes the textures of the menu's command names and draws the fixed ones */
void MenuSetupCommandLabels(void) {
    TextFill(gTextWork, 0, 0x20000);
    njSetTextureInfo(gTextTexInfo, gTextWork, MENU_TEXFMT, 0x200, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[0], gTextTexInfo, 0x89180000, TEXATTR_MEMORY);
    njSetTextureInfo(gTextTexInfo + 2, gTextWork, MENU_TEXFMT, 0x100, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[2], gTextTexInfo + 2, 0x89180002, TEXATTR_MEMORY);
    njSetTextureInfo(gTextTexInfo + 3, gTextWork, MENU_TEXFMT, 0x100, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[3], gTextTexInfo + 3, 0x89180003, TEXATTR_MEMORY);
    njSetTextureInfo(gTextTexInfo + 1, gTextWork, MENU_TEXFMT, 0x80, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[1], gTextTexInfo + 1, 0x89180001, TEXATTR_MEMORY);
    gMenuHeadingTexList.textures = gMenuHeadingTexNames;
    gMenuHeadingTexList.nbTexture = 4;
    MenuLoadTexture(&gMenuHeadingTexList);
    TextDrawSjisProportional(gMenuHeadingTexts[0], &gMenuHeadingTexList, 1, 0x80);
    TextDrawSjisProportional(gMenuHeadingTexts[1], &gMenuHeadingTexList, 2, 0x100);
    TextDrawSjisProportional(gMenuHeadingTexts[2], &gMenuHeadingTexList, 3, 0x100);
    MenuBackgroundInit(0);
}

/* makes the textures of the text of the screen being shown */
void MenuSetupScreenLabels(void) {
    s32 i;

    TextFill(gTextWork, 0, 0x20000);
    MenuFreeTextures(0x81);
    gMenuTextTexList.textures = gMenuTextTexNames;
    switch (gMenuPage) {
    case 0xFFFF:
        {
        for (i = 0; i < 8; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 8;
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        {
        for (i = 0; i < 7; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 19], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 19], &gTextTexInfo[i + 19], 0x89100013 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 19; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 26;
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        {
        for (i = 0; i < 9; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 9], gTextWork, MENU_TEXFMT, 0x100, 0x100);
            njSetTextureName(&gMenuTextTexNames[i + 9], &gTextTexInfo[i + 9], 0x89100009 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 10;
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        {
        for (i = 0; i < 6; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 16; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 6], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 6], &gTextTexInfo[i + 6], 0x89100006 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 22;
        break;
    case 0x3000:
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 10; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 1], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 1], &gTextTexInfo[i + 1], i + 0x89100001, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 11; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 11], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 11], &gTextTexInfo[i + 11], 0x8910000B + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 22;
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        {
        for (i = 0; i < 14; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 14], gTextWork, MENU_TEXFMT, 0x200, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 14], &gTextTexInfo[i + 14], 0x8910000E + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 3; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 15], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 15], &gTextTexInfo[i + 15], 0x8910000F + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 18;
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        {
        for (i = 0; i < 6; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 12], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 12], &gTextTexInfo[i + 12], 0x8910000C + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 12; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 3; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 18], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 18], &gTextTexInfo[i + 18], 0x89100012 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 21;
        break;
    case 0x6000:
    case 0x6110:
    case 0x6200:
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 1;
        break;
    case 0x7000:
        {
        for (i = 0; i < 13; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 13;
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
    case 0xE800:
    case 0xE810:
        {
        for (i = 0; i < 8; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x200, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 4; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 8], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 8], &gTextTexInfo[i + 8], 0x89100008 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 2; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 12], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 12], &gTextTexInfo[i + 12], 0x8910000C + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 2; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 14], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 14], &gTextTexInfo[i + 14], 0x8910000E + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.nbTexture = 16;
        break;
    }
    do { /* matching quirk */
        MenuLoadTexture(&gMenuTextTexList);
    } while (0);
}

void MenuScreenFade(s32 flag) {
    f32 v[2];

    FadeGet(&v[0], &v[1]);
    FadeSet(0, v[1]);
    if (flag != 0) {
        FldMoveCmdFadeLevel(0xF, 1.0f);
    } else {
        FldMoveCmdFadeLevel(0xF, 0.0f);
    }
}

void MenuDrawHelp(void) {
    TextRender r;
    u8 text[0x20];

    sysMemset(text, 0, 0x20);
    MsgTextCopy(0xE000, text, 0);
    r.texture = &gMenuHeadingTexList;
    r.page = 0;
    r.width = 0x200;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = text;
    if (text[0] != 0) {
        TextDrawLine(&r);
    } else {
        TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
    }
}
