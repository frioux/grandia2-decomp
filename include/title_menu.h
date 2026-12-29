/* What the title screen's files share. */
#ifndef TITLE_MENU_H
#define TITLE_MENU_H

#include "common.h"
#include "field_draw.h"

/* a controller, as the main executable reports it */
typedef struct {
    u8 unk0[8];
    s32 held;
    u8 unkC[4];
    u32 pressed;
} Pad;

/* the full-screen quad that fades the screen out and back */
typedef struct {
    s32 active;
    f32 alpha;  /* 0 clear to 1 covered */
    f32 depth;
    u32 color;
    f32 target;
    f32 step;   /* added to alpha each frame until it reaches the target */
} ScreenFade;

/* a texture made from memory, its name entry, and the list njSetTexture takes */
typedef struct {
    u8 data[0x2C];
} NJS_TEXINFO;

typedef struct {
    u8 data[0xC];
} NJS_TEXNAME;

struct NJS_TEXLIST {
    NJS_TEXNAME *textures;
    s32 nbTexture;
};

/* njDrawScroll's argument, a tiled background (Ninja's NJS_SCROLL) */
typedef struct {
    u16 celps;          /* 0x40 as set up */
    u16 mapHeight;      /* in cells */
    u16 mapWidth;
    s16 unk6;           /* 0; never read by the overlays */
    s16 unk8;           /* likewise */
    struct NJS_TEXLIST *tlist;
    s32 *map;           /* a u16 u and a u16 texture for each cell */
    f32 x, y;
    s32 unk1C;          /* 0 */
    s32 unk20;          /* 0 */
    f32 z;
    s16 angle;
    f32 sx, sy;
    f32 unk34[2];       /* scaled with the screen; never set */
    s16 unk3C;          /* 0 */
    f32 cx, cy;         /* the screen's centre */
    u8 unk48[0x10];     /* never touched */
    u32 attr;
    u8 unk5C[0x14];     /* never touched */
    u8 color[4];
} Scroll;

/* what njGetTextureLoadStatus returns: any of the errors gives up */
typedef struct {
    s32 unk0;           /* never read */
    s32 unk4;           /* never read */
    s32 error[3];
} TexLoadStatus;

/* the sound handles a program holds, -1 for none; only the music is used */
typedef struct {
    s32 music;
    s32 other1;
    s32 other2;         /* not even cleared */
    s32 other3;
    s32 other4;
} SoundHandles;

/* gTitleState; TITLE_LEAVING set while a state's picture fades out */
enum {
    TITLE_PRESS_START,
    TITLE_MENU,
    TITLE_DEBUG_MENU,
    TITLE_LOAD,
    TITLE_TO_LOAD = 5,
    TITLE_FROM_LOAD,
    TITLE_WARN_NO_CARD,
    TITLE_WARN_NO_SAVE
};
#define TITLE_LEAVING 0xF0

#define titleSetTextureInfo(info, image, format, width, height) \
    (*(void (**)(NJS_TEXINFO *, void *, s32, s32, s32))njSetTextureInfoSlot)(info, image, format, width, height)
#define titleSetTextureName(name, info, index, attr) \
    (*(void (**)(NJS_TEXNAME *, NJS_TEXINFO *, u32, u32))njSetTextureNameSlot)(name, info, index, attr)

#endif
