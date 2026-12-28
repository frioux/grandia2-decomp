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

extern IopStatus *sndIopStatus;
extern s8 sndIopStatusRecvBusy; /* a status fetch is in flight */
extern s8 sndIopCmdDmaBusy; /* a command batch has been sent */
extern s8 sndIopStringCmdPending; /* the queued batch holds a file name */
extern s16 sndIopCmdSeq; /* next sequence number */
extern s16 sndIopCmdDmaId; /* DMA id of the batch */
extern s32 sndIopCmdCount; /* commands queued */
extern s8 sndIopCmdLock; /* queue lock */
extern s32 *sndIopHeader; /* configuration block the IOP driver wrote */
extern void *sndIopStatusAddr; /* status block in IOP memory */
extern s32 sndIopCmdAddr; /* command buffer in IOP memory */
extern s16 sndIopCmdBatchSeq; /* sequence number of the batch */
extern IopCommand *sndIopCmdBufPtr; /* the queue */
extern u8 sndIopStatusRecvData[0x40];
extern SifDmaTransfer sndIopCmdDmaDesc;

extern FsHandle sndStrmSlots[];
extern u8 sndFsSectorBuf[0x800];
extern u8 *sndFsDirBuf; /* scratch memory for reading directories */
extern s32 sndStrmFetchSlot; /* handle whose transfer is under way, or negative */
extern s32 sndFsRootDirLsn;
extern s32 sndFsRootDirSize;
extern FsEntry *sndFsRootDir; /* current directory */
extern FsEntry *sndFsCurDir;
extern char sndFsNameBuf[];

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
    total = (sndStrmSlots[handle].size >> 11) + ((sndStrmSlots[handle].size & 0x7FF) != 0);
    if (total < sectors + first) {
        sndStrmSlots[handle].busy = 0;
        sndStrmSlots[handle].size = 0;
        sndStrmFetchSlot = -0x10;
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
        entry = sndFsRootDir;
    next:
        last = 0;
        for (i = 0; (sndFsNameBuf[i] = *p++) != 0; ) {
            if (sndFsNameBuf[i] == '/' || sndFsNameBuf[i] == '\\') {
                sndFsNameBuf[i] = 0;
                last = 1;
                break;
            }
            i++;
            if (i == 16) {
                goto fail;
            }
        }
        while (entry->lba > 0 && strcmp(entry->name, sndFsNameBuf) != 0) {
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
