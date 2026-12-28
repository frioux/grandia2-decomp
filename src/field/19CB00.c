#include "common.h"

typedef struct {
    u8 group;
    u8 file;
} GroupFile;

typedef struct {
    s32 count;
    GroupFile entries[1];
} GroupTable;

typedef struct {
    s32 unk0;
    s32 sound;
    void *source;
    s32 unkC;
} Request;

extern GroupTable D_002371A0;
extern s32 D_00237234;
extern s32 D_0023A350;
extern char D_0023FFC0[];
extern char D_00246760[];

void func_00207950(s32 mode, char *format, char *out, s32 count);
s32 func_00207A38(s32 mode, s32 file);
void func_00207AB0(s32 file, s32 sectors, void *buffer);
s32 func_00207AF8(s32 file);

/* Loads the sound bank of the group `id` belongs to. */
s32 SndLoadGroupBank(s32 id) {
    s32 group = (id >> 8) & 0xFF;
    s32 found = 0;
    s32 i;
    u8 file;
    s32 handle;
    s32 sectors;
    s16 *buffer;
    Request r;

    D_00237234 = id;
    for (i = 0; i < D_002371A0.count; i++) {
        if (D_002371A0.entries[i].group == group) {
            file = D_002371A0.entries[i].file;
            found = 1;
            break;
        }
    }
    if (!found) {
        return 1;
    }
    (*(s32 (**)(s32))0x1003A4)(D_0023A350);
    { char *name = D_00246760; func_00207950(0x80, D_0023FFC0, name, D_002371A0.count); }
    handle = func_00207A38(0x80, file);
    sectors = (*(s32 (**)(s32))0x100018)(handle);
    buffer = (*(s16 *(**)(s32))0x1017A8)(sectors << 11);
    func_00207AB0(handle, sectors, buffer);
    while (func_00207AF8(handle) != 3) {
    }
    (*(void (**)(s32))0x100004)(handle);
    r.sound = *buffer;
    r.unk0 = 0;
    r.source = buffer;
    r.unkC = 0;
    do { /* matching quirk */
        (*(void (**)(Request *))0x102248)(&r);
    } while (0);
    (*(void (**)(void))0x102250)();
    (*(void (**)(void *))0x101798)(buffer);
    return 0;
}
