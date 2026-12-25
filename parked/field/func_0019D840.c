#pragma nosched
#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;
extern SndSlot *D_00237244; /* D_00237238.slots */
extern s32 D_002467DC;      /* sound number of the background sound; 0: none */
extern s32 D_002467E0;      /* its handle */
extern s32 D_002467E4;      /* its volume */
extern char D_00246750[];   /* error message buffer */
extern char D_0023FFD8[];   /* its format */
extern char D_0023FFE0[];
extern f32 D_00239E08;
extern f32 D_0023722C;

s32 func_0019C318(void);
s32 func_0019C5A0(s32 type);
void func_00207828(s32 code, char *note);
void func_002148A8(f32 *out, f32 *in);

/* Prepares `sound` on slot `handle`. */
s32 func_0019D840(s32 handle, s32 sound) {
    struct {
        s32 handle;
        s32 sound;
        s32 unk8;
        s32 unkC;
    } request;
    s32 error;

    request.handle = handle;
    request.sound = sound;
    request.unk8 = 0;
    request.unkC = 0;
    error = sdPrepare(&request);
    if (error == 0) {
        SndSetVolume(handle, 0xFF, 0);
//{
        D_00237238.slots[handle].used = 1;
        D_00237238.slots[handle].sound = sound;
//|
        (*(D_00237238.slots + handle)).used = 1;
        (*(D_00237238.slots + handle)).sound = sound;
//|
        ((SndSlot *)(handle * 8 + (s32)D_00237238.slots))->used = 1;
        ((SndSlot *)(handle * 8 + (s32)D_00237238.slots))->sound = sound;
//|
        {
            SndSlot *slot = &D_00237238.slots[handle];
            slot->used = 1;
        }
        D_00237238.slots[handle].sound = sound;
//}
        return handle;
    }
//{
    sysSprintf(D_00246750, D_0023FFD8, sound);
    func_00207828(0x70000, D_00246750);
//|
    {
        char *text = D_00246750;
        sysSprintf(text, D_0023FFD8, sound);
        func_00207828(0x70000, text);
    }
//}
    return error;
}
