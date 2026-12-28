#include "fs.h"
/* G: 8 */

/* The link to the sound driver on the IOP: a queue of commands sent by DMA,
   and a status block fetched back the other way. */

extern void iopUpdate(void);
extern void iopDelay(void);
extern s32 sceSifLoadModule(const char *path, s32 args, void *argp);
extern s32 SifDmaStat(s32 id);
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern void FlushCache(s32 mode);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);

extern IopStatus *D_004017A0;
extern s8 D_00401780; /* a status fetch is in flight */
extern s8 D_00401782; /* a command batch has been sent */
extern s8 D_00401783; /* the queued batch holds a file name */
extern s16 D_00401784; /* next sequence number */
extern s16 D_00401786; /* DMA id of the batch */
extern s32 D_00401788; /* commands queued */
extern s8 D_00401798; /* queue lock */
extern s32 *D_0040179C; /* configuration block the IOP driver wrote */
extern void *D_004017A4; /* status block in IOP memory */
extern s32 D_004017A8; /* command buffer in IOP memory */
extern s16 D_004017B0; /* sequence number of the batch */
extern IopCommand *D_004017B4; /* the queue */
extern u8 D_00DBD080[0x40];
extern SifDmaTransfer D_00DBD0C0;

extern FsHandle D_003F2BD0[];
extern u8 D_003F2C80[0x800];
extern u8 *D_00401A00; /* scratch memory for reading directories */
extern s32 D_004017BC; /* handle whose transfer is under way, or negative */
extern s32 D_004017EC;
extern s32 D_004017F0;
extern FsEntry *D_004017FC; /* current directory */
extern FsEntry *D_00401800;
extern char D_00DBD5A8[];

extern s32 strcmp(const char *a, const char *b);
extern s32 fsOpen(char *path);
extern s32 fsSeek(s32 handle, s32 sector);
extern s32 fsRead(s32 handle, s32 sectors);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsClose(s32 handle);
extern s32 fsReadSectors(void *destination, s32 lba, s32 sectors);
extern s32 fsReadTree(s32 lba, s32 size, FsEntry *out);

s32 fsReadPart(char *path, u8 *destination, s32 first, s32 sectors);
s32 fsFind(char *path, FsInfo *info);

s32 fsReadFile(char *path, u8 *destination) {
    FsInfo info;
    s32 size;
    s32 sectors;

    size = fsFind(path, &info);
    if (size >= 0) {
        sectors = size >> 11;
        if (size & 0x7FF) {
            sectors++;
        }
        size = fsReadPart(path, destination, 0, sectors) << 11;
    }
    return size;
}

s32 fsReadPart(char *path, u8 *destination, s32 first, s32 sectors) {
    s32 handle;
    s32 done;
    s32 count;
    s32 size;
    s32 total;

    handle = fsOpen(path);
    if (handle < 0) {
        return handle;
    }
    total = (D_003F2BD0[handle].size >> 11) + ((D_003F2BD0[handle].size & 0x7FF) != 0);
    if (total < sectors + first) {
        D_003F2BD0[handle].busy = 0;
        D_003F2BD0[handle].size = 0;
        D_004017BC = -0x10;
        return -4;
    }
    fsSeek(handle, first);
    count = fsRead(handle, sectors);
    if (count < 0) {
        return count;
    }
    done = 0;
    while (done < sectors) {
        iopUpdate();
        for (size = 9999; --size >= 0;) {
        }
        iopDelay();
        count = fsAvailable(handle, 0);
        if (count > 0) {
            if (fsTransfer(handle, destination, count) < 0) {
                done = -count;
                break;
            }
            destination += count << 11;
            done += count;
        }
    }
    while (fsClose(handle) != 0) {
        iopUpdate();
        iopDelay();
    }
    iopUpdate();
    iopDelay();
    return done;
}

/* Looks a path up from the current directory, one component at a time; gives
   the file's size, and in `info` where it is. */
s32 fsFind(char *path, FsInfo *info) {
    FsEntry *entry;
    s32 i;
    s32 last;
    char *p;
    if (info == 0) {
        return -0xC;
    }
    if (path == 0) {
        return -1;
    }
    do {
        p = path;
        entry = D_004017FC;
    next:
        last = 0;
        for (i = 0; (D_00DBD5A8[i] = *p++) != 0; ) {
            if (D_00DBD5A8[i] == '/' || D_00DBD5A8[i] == '\\') {
                D_00DBD5A8[i] = 0;
                last = 1;
                break;
            }
            i++;
            if (i == 16) {
                goto fail;
            }
        }
        while (entry->lba > 0 && strcmp(entry->name, D_00DBD5A8) != 0) {
            entry++;
            if (entry->lba == -1) {
                return -1;
            }
        }
        if (entry->type != 2 && last == 0) {
            info->lba = entry->lba;
            return info->size = entry->size;
        }
    } while (0);
    entry = entry->children;
    goto next;
fail:
    return -1;
}
