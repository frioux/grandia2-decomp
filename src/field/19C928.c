#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 sound;
    s16 *source;
    s32 unkC;
} Request;

extern s32 D_0023A34C;
extern char D_0023FFB0[];

s32 FieldGdFsOpen(char *name, s32 arg);
s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer);
void *FieldHeapAlloc(s32 size);
void FieldHeapFree(void *buffer);

void SndLoadFieldBank(void) {
    Request r;
    s32 position;
    s32 sectors;
    s32 file = FieldGdFsOpen(D_0023FFB0, D_0023A34C);
    s16 *buffer;

    gdFsGetFileSize(file, &position);
    gdFsGetFileSctSize(file, &sectors);
    buffer = FieldHeapAlloc(sectors << 11);
    FieldGdFsRead(file, sectors, buffer);
    gdFsClose(file);
    {
        s32 sound = *buffer;
        r.source = buffer;
        r.unk0 = 0;
        do { /* matching quirk */
        } while (0);
        r.sound = sound;
        r.unkC = 0;
    }
    do { /* matching quirk */
        sdLoadBank(&r);
    } while (0);
    sdFlush();
    FieldHeapFree(buffer);
}
