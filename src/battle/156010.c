#include "common.h"
#include "battle.h"

typedef struct {
    s32 actor;
    s32 unk4;
    s32 step;
} LineWork;

typedef struct {
    u8 unk0[0x78];
    s32 move;
    u8 unk7C[0x9C];
    LineWork *work;
    s32 unk11C;
    s32 *record;
} Object;

/* Per actor: two lines for each move, one picked at random. */
typedef struct {
    s16 line[40][2];
} ActorLines;

typedef struct {
    u8 unk0[0x17];
    s8 kind;
    u8 unk18[0x54];
} Move;

typedef struct {
    void *unk0;
    void *unk4;
    s32 step;
} LoadWork;

extern ActorLines *D_00161B14;
extern Move *gPartyMoves;
extern void *D_00161874;
extern void VoicePlayStream(s32 sound);
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *func_0010F748(u8 **stream);
extern void func_0010F570(void *block);

void func_00156010(Object *object) {
    LoadWork *work = (LoadWork *)object->work;
    s32 *record = object->record;
    u8 *stream;
    s32 status[4];

    switch (work->step) {
    case 1: {
        s32 move = object->move - 1;

        VoicePlayStream(((D_00161B14 + *record) - 1)->line[move][(*(s32 (**)(void))0x101970)() * (1.0f / 32768) < 0.5f ? 0 : 1]);
        work->step++;
        break;
    }
    case 2:
        switch (gPartyMoves[object->move].kind) {
        case 3:
        case 6:
        case 10:
            if (ArchiveReadAsync(4, (*record - 1) * 16 | 9, 0) != 0) {
                work->step++;
            }
            break;
        default:
            if (ArchiveReadAsync(4, (*record - 1) * 16 | 8, 0) != 0) {
                work->step++;
            }
            break;
        }
        break;
    case 3:
        stream = PackEntry(D_00161874, 0);
        work->unk0 = func_0010F748(&stream);
        work->unk4 = PackEntryCopy(D_00161874, 1);
        func_0010F570(D_00161874);
        work->step++;
        break;
    case 4:
        mSdGetStatus(0x7D, status);
        if ((u32)(*(u8 *)status - 1) < 2) {
            work->step = 0;
        }
        break;
    }
}
