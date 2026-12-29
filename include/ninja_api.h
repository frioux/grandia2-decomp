/*
 * The Ninja functions of the main executable (src/main/nj_*.c and the th*
 * renderer), as the executable's own code calls them.  The overlays call them
 * through slots.h's macros of the same names, so do not include both.
 */
#ifndef NINJA_API_H
#define NINJA_API_H

#include "ninja.h"

extern void njMemCopy32(void *destination, const void *source, s32 words);
extern void njSetAspect(f32 x, f32 y);
extern void njSetBackColor(u32 c0, u32 c1, u32 c2);
extern void njSetBorderColor(u32 color);
extern s32 njSetVSyncFunction(void (*function)(void));
extern void njWaitVSync(void);
extern void njStopDisplay(void);
extern void njChangeSystem(s32 mode, s32 frame, s32 count);
extern void njInitVertexBuffer(s32 opaque, s32 opaqueModifier, s32 trans, s32 transModifier, s32 punchThrough);

extern void njPrintC(s32 position, const char *text);
extern void njPrintSize(s32 size);
extern void njInitPrint(void *work, s32 size, s32 texture);

extern void njInitTexture(void *memory, u32 count);
extern void njInitTextureBuffer(void *buffer, s32 size);
extern void njExitTexture(void);
extern void njReleaseTextureAll(void);
extern void njSetTextureName(NJS_TEXNAME *name, void *file, u32 globalIndex, u32 attr);
extern s32 njLoadTexture(NJS_TEXLIST *list);
extern void njSetTexture(NJS_TEXLIST *list);
extern void njSetTextureInfo(NJS_TEXINFO *info, void *image, s32 format, s32 width, s32 height);
extern void njReLoadTextureNum(s32 globalIndex, void *image, s32 attr, s32 level);
extern void njReLoadRectangleTexturePartNum(s32 globalIndex, void *image, s32 attr, void *rect);

extern void njDrawTexture(NJS_TEXTURE_VTX *p, s32 count, s32 number, s32 transparent);
extern void njDrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 priority, u32 attr);

#endif
