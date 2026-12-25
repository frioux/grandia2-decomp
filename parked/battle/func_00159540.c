/* Parked: score 305. Finishes an actor's extra model load; the record number is computed in other registers. */
#include "common.h"
#include "battle.h"

typedef struct {
    void *model;
    void *motion;
    void *data;
    s32 pending;
} Load159540;

typedef struct {
    u8 pad0[0x118];
    Load159540 *load;
    u8 pad11C[4];
    s32 *id;
} Actor159540;

extern void *D_00161874;
extern s32 ArchiveReadAsync(s32, s32, void *);
extern void *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *func_0010F748(void *);
extern void func_0010F570(void *);

/* Finishes loading an actor's extra model once its archive read is done. */
void func_00159540(Actor159540 *actor) {
    Load159540 *load = actor->load;
    s32 *id = actor->id;
    void *entry;
    s32 n;

    if (load->pending != 1) {
        return;
    }
    n = *id;
    if (n < 0x33) {
        n -= 1;
    } else {
        n -= 0x15;
    }
//{
    if (ArchiveReadAsync(5, n * 5 + 2, 0) == 0) {
//|
    n = n * 5 + 2;
    if (ArchiveReadAsync(5, n, 0) == 0) {
//|
    n *= 5;
    if (ArchiveReadAsync(5, n + 2, 0) == 0) {
//}
        return;
    }
    entry = PackEntry(D_00161874, 0);
    load->model = func_0010F748(&entry);
    entry = PackEntry(D_00161874, 2);
    if (entry != D_00161874) {
        load->motion = func_0010F748(&entry);
    } else {
        load->motion = NULL;
    }
    load->data = PackEntryCopy(D_00161874, 1);
    func_0010F570(D_00161874);
    load->pending = 0;
}
