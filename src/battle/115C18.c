#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x44];
    u32 pressed;
} Pad00161808;

typedef struct {
    u8 data[0x30];
} Image001158C0;

typedef struct {
    Image001158C0 *image;
    s32 unk4;
} Texture001158C0;

typedef struct {
    s32 shown;
    s32 unk4;
} Help00115C18;

extern Pad00161808 btlPads;
extern s32 btlDebugCursor;
extern Help00115C18 btlScreenFxKind;
extern u8 D_16CBD8[];
extern Texture001158C0 btlScreenFxTexList;
extern char D_00167518[];
extern char D_00167530[];
extern char D_00167540[];
extern char D_00167550[];
extern char D_00167558[];
extern char D_00167560[];
extern char D_00167570[];
extern char D_00167580[];
extern char D_00167588[];
extern void DbgBtlPrintCursor(s32, s32);

#define MESSAGE(where, text) (*(void (**)(s32, char *))njPrintSlot)(where, text)

/* The page of choices with a picture that L1 brings up. */
void DbgBtlScreenFxPage(void) {
    Image001158C0 image;
    s32 *buffer;
    Help00115C18 *help = &btlScreenFxKind;

    if (btlPads.pressed & 0x40) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 3;
        }
    } else if (btlPads.pressed & 0x80) {
        if (++btlDebugCursor >= 4) {
            btlDebugCursor = 0;
        }
    }
    if (btlPads.pressed & 4) {
        if (help->shown == 0) {
            if (btlDebugCursor != 0) {
                buffer = ((s32 *(*)(s32)) *(s32 *)memAllocSlot)(0x100000);
                *buffer = 0;
                ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)njSetTextureInfoSlot)(&image, buffer, 0x901, 0x400, 0x200);
                ((s32 (*)(void *, void *, s32, s32)) *(s32 *)njSetTextureNameSlot)(D_16CBD8, &image, 0xFF, 0x40800000);
                btlScreenFxTexList.image = (Image001158C0 *) D_16CBD8;
                btlScreenFxTexList.unk4 = 1;
                ((s32 (*)(Texture001158C0 *)) *(s32 *)njLoadTextureSlot)(&btlScreenFxTexList);
                (*(void (**)(s32 *))memFreeSlot)(buffer);
            }
        } else if (btlDebugCursor == 0) {
            (*(void (**)(Texture001158C0 *))njReleaseTextureSlot)(&btlScreenFxTexList);
        }
        help->unk4 = 0;
        help->shown = btlDebugCursor;
    }
    MESSAGE(0x10007, D_00167518);
    DbgBtlPrintCursor(2, 10);
    switch (help->shown) {
    case 0:
        MESSAGE(0x10008, D_00167530);
        break;
    case 1:
        MESSAGE(0x10008, D_00167540);
        break;
    case 2:
        MESSAGE(0x10008, D_00167550);
        break;
    case 3:
        MESSAGE(0x10008, D_00167558);
        break;
    }
    switch (btlDebugCursor) {
    case 0:
        MESSAGE(0x4000A, D_00167560);
        break;
    case 1:
        MESSAGE(0x4000A, D_00167570);
        break;
    case 2:
        MESSAGE(0x4000A, D_00167580);
        break;
    case 3:
        MESSAGE(0x4000A, D_00167588);
        break;
    }
}
