#include "common.h"
#include "slots.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} __attribute__((aligned(4))) Color00108818;

extern s32 btlFogPending;
extern s32 btlFogTable[];
extern Color00108818 btlFogRgb;
extern f32 btlFogNear;
extern f32 btlFogFar;
extern f32 btlFogBrightness;
extern f32 btlCameraShotDistance;
extern f32 BtlCamFovScale(void);

void BtlFogApply(void) {
    Color00108818 color;
    f32 scale;
    f32 x;
    s32 *buffer;

    if (btlFogPending != 0) {
        if (btlFogPending == 2) {
            scale = btlFogBrightness;
            color.a = 0xFF;
            color.b = btlFogRgb.b * scale;
            color.g = btlFogRgb.g * scale;
            color.r = btlFogRgb.r * scale;
            (*(void (**)(Color00108818))njSetFogColorSlot)(color);
        } else {
            (*(void (**)(Color00108818))njSetFogColorSlot)(btlFogRgb);
            if (btlFogPending == 3) {
                buffer = btlFogTable;
                x = btlFogNear * BtlCamFovScale();
                scale = BtlCamFovScale();
                njGenerateFogTable3(buffer, x, btlFogFar - btlCameraShotDistance + btlCameraShotDistance * scale);
            }
        }
        njSetFogTable(btlFogTable);
        btlFogPending = 0;
    }
}

typedef struct {
    u8 data[0x30];
} Image00108998;

typedef struct {
    s32 image;
    s32 unk4;
} Texture00108998;

void BtlTexCreateBlank(s32 data, Texture00108998 *texture, s32 width, s32 height, s32 id) {
    Image00108998 image;
    s32 *buffer;
    buffer = ((s32 *(*)(s32)) *(s32 *)memAllocSlot)((width * height) * 2);
    *buffer = 0;
    ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)njSetTextureInfoSlot)(&image, buffer, 0x902, width, height);
    texture->image = data;
    texture->unk4 = 1;
    ((void (*)(s32, void *, s32, s32)) *(s32 *)njSetTextureNameSlot)(data, &image, id + 0x110, 0x40800000);
    ((s32 (*)(Texture00108998 *)) *(s32 *)njLoadTextureSlot)(texture);
    ((void (*)(s32 *)) *(s32 *)memFreeSlot)(buffer);
    NO_TAIL_CALL();
}
