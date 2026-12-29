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
