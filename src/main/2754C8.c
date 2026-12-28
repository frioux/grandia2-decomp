#include "common.h"
/* G: 8 */

typedef struct SndFsDirEntry {
    s8 name[14];
    s16 flags;
    s32 lsn;
    s32 size;
    struct SndFsDirEntry *child;
    s32 unk1C;
} SndFsDirEntry;
extern SndFsDirEntry *D_004017FC;
extern s8 D_00DBD5A8[];
s32 strcmp(s8 *, s8 *);
s32 fsFind(u8 *path, s32 *out) {
    SndFsDirEntry *e;
    s32 i;
    s32 isDir;
    u8 *src;

    if (out == ((void *)0)) {
        return -12;
    }
    if (path == ((void *)0)) {
        return -1;
    }

    do {
        src = path;
        e = D_004017FC;
    next:
        isDir = 0;
        for (i = 0; (D_00DBD5A8[i] = *src++) != 0; ) {
            if (D_00DBD5A8[i] == '/' || D_00DBD5A8[i] == '\\') {
                D_00DBD5A8[i] = 0;
                isDir = 1;
                break;
            }
            i++;
            if (i == 16) {
                goto fail;
            }
        }
        while (e->lsn > 0 && strcmp(e->name, D_00DBD5A8) != 0) {
            e++;
            if (e->lsn == -1) {
                return -1;
            }
        }
        if (e->flags != 2 && isDir == 0) {
            out[0] = e->lsn;
            return out[1] = e->size;
        }
    } while (0);
    e = e->child;
    goto next;
fail:
    return -1;
}
