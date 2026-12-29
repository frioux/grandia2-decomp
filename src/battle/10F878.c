#include "common.h"
#include "slots.h"

typedef struct {
    u8 data[0x2C];
} Image0010F878;

typedef struct {
    s32 name;
    s32 unk4;
    s32 unk8;
} Texture0010F878;

typedef struct {
    Texture0010F878 *textures;
    s32 count;
} TextureList0010F878;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Header0010F878;

extern void *PackEntry(void *, s32);

void BtlTexListLoadPack(void *pack, TextureList0010F878 *list) {
    Header0010F878 header;
    s32 magic;
    Image0010F878 *image;
    Image0010F878 *images;
    Texture0010F878 *texture;
    s32 count;
    u32 *flags;

    count = list->count;
    texture = list->textures;
    images = (*(Image0010F878 *(**)(s32))memAllocSlot)(count * sizeof(Image0010F878));
    for (image = images; count > 0; count--, image++, texture++) {
        (*(void (**)(void *, void *, s32, s32, s32))njSetTextureInfoSlot)(image, PackEntry(pack, texture->name), 0, 0, 0);
        flags = njLoadPvrHeader(&header, &magic, *(s32 *)image);
        if (flags != 0 && (u32)(magic - 0x22814) < 2) {
            flags -= 2;
            *flags |= 0x8000;
        }
        (*(void (**)(void *, void *, s32, s32))njSetTextureNameSlot)(texture, image, 0, 0x40000000);
    }
    (*(void (**)(TextureList0010F878 *))njLoadTextureSlot)(list);
    memFree(images);
    NO_TAIL_CALL();
}
