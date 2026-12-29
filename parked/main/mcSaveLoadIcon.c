/* score 210: the saved registers of the buffer and size arguments are swapped. */
#include "common.h"

typedef struct {
    s32 port;
    char path[0x54];
    s32 fd;
    void *file;
    s32 result;
} McWork;

extern s32 mcScreenState;
extern s32 mcScreenStep;
extern McWork mcWork;
extern char D_003FABE8[];
extern void sysChangeDir(const char *);
extern void *sysFileOpen(const char *, s32);
extern void gdFsGetFileSize(void *, s32 *);
extern s32 gdFsGetStat(void *);
extern s32 gdFsReqRd32(void *, s32, void *);
extern void gdFsClose(void *);
extern void *memAlloc(s32);
extern void memFree(void *);

/* Read a whole file into a new buffer, a step per call. */
s32 mcSaveLoadIcon(const char *name, void **buffer, s32 *size) {
    s32 sectors;
    s32 r = 0;
    s32 status;

    switch (mcScreenStep) {
    case 0:
        mcWork.result = 0;
        sysChangeDir(D_003FABE8);
        mcWork.file = sysFileOpen(name, 0);
        if (mcWork.file == 0) {
            return mcWork.result = -0xF8;
        }
        gdFsGetFileSize(mcWork.file, size);
        sectors = (*size + 0x7FF) >> 11;
        *buffer = memAlloc((*size + 0x7FF) / 0x800 << 11);
        if (*buffer == 0) {
            goto fail;
        }
        mcScreenStep++;
    case 1:
        status = gdFsReqRd32(mcWork.file, sectors, *buffer);
        if (status <= 0) {
        fail:
            gdFsClose(mcWork.file);
            memFree(*buffer);
            *buffer = 0;
            mcWork.result = -0xF8;
            return -0xF8;
        }
        mcScreenStep++;
    case 2:
        r = gdFsGetStat(mcWork.file);
        if (r == 2) {
            r = 0;
        } else {
            if (r == 5) {
                memFree(*buffer);
                *buffer = 0;
                mcWork.result = -0xF8;
                r = -0xF8;
            } else {
                r = 0;
            }
            gdFsClose(mcWork.file);
            mcWork.file = 0;
            mcScreenStep = 0;
            mcScreenState++;
        }
        break;
    }
    return r;
}
