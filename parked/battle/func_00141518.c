/* Parked: score 678. Opens a popup; the order of the first stores and so a saved register differ. */
#include "common.h"
#include "btl_panel.h"
#include "slots.h"

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} TexName;

typedef struct {
    TexName *names;
    u32 count;
} TexList;

typedef struct {
    u8 data[0x30];
} TexInfo;

typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    s32 arg;
    s32 owner;
    TexName names[2];
    TexList list;
    Panel panel;
} Popup;

extern Popup *D_001703F8;
extern void *func_0010F410(s32);

/* Makes the popup of an owner, or restarts it for a new one. */
void func_00141518(s32 owner, s32 arg) {
    Popup *popup = D_001703F8;

    if (popup == 0) {
        TexInfo info;
        TexName *name;
        Panel *panel;
        u32 *pixels;
        s32 i;

        D_001703F8 = func_0010F410(0x60);
        popup = D_001703F8;
        panel = &popup->panel;
        panel->width = 256.0f;
        panel->height = 128.0f;
        panel->z = -2.0f;
        panel->kind = 0;
        panel->alpha = 0.0f;
        popup->state = 0;
        popup->arg = arg;
        popup->owner = owner;
        pixels = ((u32 * (*)(s32)) * (s32 *)memAllocSlot)(0x4000);
        *pixels = 0;
        ((void (*)(TexInfo *, u32 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(&info, pixels, 0x8902, 0x100, 0x20);
        name = popup->names;
        popup->list.names = name;
        popup->list.count = 2;
        for (i = 2; i > 0; i--, name++) {
            ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                name, &info, i + 0x120, 0x40800000);
        }
        ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&popup->list);
        ((void (*)(void *)) * (s32 *)memFreeSlot)(pixels);
    } else if (popup->owner != owner) {
        popup->arg = arg;
        popup->owner = owner;
        popup->state = 0;
    }
}
