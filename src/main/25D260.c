#include "common.h"

void func_0025D260(void) {
}

typedef struct {
    u32 format;
    u16 width;
    u16 height;
} PvrHeader;

typedef struct {
    u32 *texture;
    u32 attr;
    u32 gbix;
} Entry;

typedef struct {
    u8 pad0[0x14];
    u32 *texture;
    u8 pad18[0x1C];
    s32 unk34;
} Slot;

extern u8 *njLoadPvrHeader(PvrHeader *, u32 *, u8 *);
extern Slot *thTexMemListGet(u32);
extern void thTexSetFormat(u32 *, u32, u32, u32);
extern void thTexInfoCopy(u32 *, u32 **);

void njSetTextureName(Entry *entry, u32 *data, u32 gbix, u32 attr) {
    PvrHeader header;
    u32 number[4];
    u8 *pixels = (u8 *)data;
    s32 loaded = 0;

    entry->texture = data;
    entry->attr = attr;
    if (attr & 0x40000000) {
        pixels = njLoadPvrHeader(&header, number, (u8 *)*data);
        if (pixels != 0) {
            loaded = 1;
            *data = (u32)pixels;
            thTexSetFormat(data + 1, header.format, header.width, header.height);
            entry->gbix = number[0];
        }
    }
    if (attr & 0x800000) {
        entry->gbix = gbix;
    }
    if (loaded) {
        Slot *slot = thTexMemListGet(entry->gbix);

        u32 *texture = entry->texture;

        entry->attr |= 0x800000;
        if (slot != 0) {
            thTexInfoCopy(texture, &slot->texture);
            slot->texture = (u32 *)pixels;
            slot->unk34 = 0;
            entry->texture = 0;
        }
    }
}
