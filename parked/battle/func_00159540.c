#include "common.h"
#include "battle.h"

/* A battle object as far as its loading routines use it. */
typedef struct {
    u8 unk0[0x118];
    void *work;
    s32 unk11C;
    s32 *record; /* the party record: its first word is the character */
} BattleObject;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    s32 state;
} LoadWork;

extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *func_0010F748(u8 **stream);
extern void func_0010F570(void *block);
extern s32 *D_00161874;

static inline s32 ModelEntry(s32 model, s32 n) {
    return model * 5 + n;
}

void func_00159540(BattleObject *object) {
    LoadWork *work = object->work;
    s32 *record = object->record;
    u8 *stream;
    s32 i;
    s32 entry;

    if (work->state == 1) {
        i = *record;
        if (i < 0x33) {
            i -= 1;
        } else {
            i -= 0x15;
        }
        entry = i * 5 + 2;
        entry = 2;
        if (ArchiveReadAsync(5, i * 5 + entry, 0) != 0) {
            stream = PackEntry(D_00161874, 0);
            work->unk0 = func_0010F748(&stream);
            stream = PackEntry(D_00161874, 2);
            if (stream != (u8 *)D_00161874) {
                work->unk4 = func_0010F748(&stream);
            } else {
                work->unk4 = 0;
            }
            work->unk8 = PackEntryCopy(D_00161874, 1);
            func_0010F570(D_00161874);
            work->state = 0;
        }
    }
}
