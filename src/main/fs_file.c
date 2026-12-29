/* The disc file system (fs): handles, directories, and reading and writing
 * through the IOP's buffers. */
/* G: 8 */
#include "fs.h"
#include "common.h"
#include "sce_sif.h"

/* The link to the sound driver on the IOP: a queue of commands sent by DMA,
   and a status block fetched back the other way. */
extern IopStatus *sndIopStatus;
extern void iopUpdate(void);
extern void iopDelay(void);
extern s32 sceSifLoadModule(const char *path, s32 args, void *argp);
extern s32 SifDmaStat(s32 id);
extern s32 SifSetDma(sceSifDmaData *transfer, s32 count);
extern void FlushCache(s32 mode);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);
extern s8 sndIopStatusRecvBusy;
/* a status fetch is in flight */
extern s8 sndIopCmdDmaBusy;
/* a command batch has been sent */
extern s8 sndIopStringCmdPending;
/* the queued batch holds a file name */
extern s16 sndIopCmdSeq;
/* next sequence number */
extern s16 sndIopCmdDmaId;
/* DMA id of the batch */
extern s32 sndIopCmdCount;
/* commands queued */
extern s8 sndIopCmdLock;
/* queue lock */
extern s32 *sndIopHeader;
/* configuration block the IOP driver wrote */
extern void *sndIopStatusAddr;
/* status block in IOP memory */
extern s32 sndIopCmdAddr;
/* command buffer in IOP memory */
extern s16 sndIopCmdBatchSeq;
/* sequence number of the batch */
extern IopCommand *sndIopCmdBufPtr;
/* the queue */
extern u8 sndIopStatusRecvData[0x40];
extern sceSifDmaData sndIopCmdDmaDesc;
extern FsHandle sndStrmSlots[];
extern u8 sndFsSectorBuf[0x800];
extern u8 *sndFsDirBuf;
/* scratch memory for reading directories */
extern s32 sndStrmFetchSlot;
/* handle whose transfer is under way, or negative */
extern s32 sndFsRootDirLsn;
extern s32 sndFsRootDirSize;
extern FsEntry *sndFsRootDir;
/* current directory */
extern FsEntry *sndFsCurDir;
extern char sndFsNameBuf[];
extern s32 strcmp(const char *a, const char *b);
extern s32 fsReadSectors(void *destination, s32 lba, s32 sectors);
extern s32 fsReadTree(s32 lba, s32 size, FsEntry *out);
extern s32 sndFsDirStackDepth;
/* current directory */
extern void *sndFsDirStack[7];
extern char sndStrmLastName[];
extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern s32 fsTransferDone(void);
extern s32 fsFetch(u8 *source, u8 *destination, s32 size);
extern s8 sndStrmFetchWrapped;
/* next command sequence number */
extern s16 sndIopWaitSeq;
extern u8 *sndStrmFetchDst2;
extern s32 sndStrmFetchCount;
extern s32 sndStrmFetchRemain;
extern s16 sndStrmUploadSeq;
extern s16 sndStrmUploadDmaId;
/* DMA id of the data being written */
extern s32 sndStrmUploadSlot;
extern s32 sndStrmUploadCount;
extern s32 sndStrmUploadRemain;
extern s32 sndStrmUploadLastOfs;
extern u8 *sndStrmUploadSrc2;
extern sceSifDmaData sndStrmUploadDmaDesc;
extern u8 sndIopRecvData[0x20];
/* the client used to copy from the IOP */
extern s8 sndIopRecvBusy;

s32 fsOpen(char *path);
s32 fsSeek(u32 handle, s32 sector);
s32 fsRead(u32 handle, s32 sectors);
s32 fsAvailable(u32 arg0, FsBuffer *arg1);
s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
s32 fsClose(u32 handle);
s32 fsReadPart(char *path, u8 *destination, s32 first, s32 sectors);
s32 fsFind(char *path, FsInfo *info);
s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
s32 fsPumpTransfer(u32 handle);
s32 fsPumpWrite();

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

s32 fsDiscStatus(DiscStatus *status) {
    IopStatus *iop;

    iop = sndIopStatus;
    if (status != 0) {
        status->state = iop->discState;
        status->error = iop->discError;
        status->zero = 0;
        status->unk = iop->unk28;
        status->type = iop->discType;
    }
    return iop->discType;
}

s32 fsUnused0(void) {
    return 0;
}

static inline void spin(s32 loops) {
    while (loops-- > 0) {
    }
}

s32 fsPushDirectory(void) {
    if (sndFsDirStackDepth < 7) {
        sndFsDirStack[sndFsDirStackDepth] = sndFsCurDir;
        sndFsDirStackDepth++;
        return 0;
    }
    return -5;
}

s32 fsPopDirectory(void) {
    if (sndFsDirStackDepth <= 0) {
        return -5;
    }
    sndFsDirStackDepth--;
    sndFsCurDir = sndFsDirStack[sndFsDirStackDepth];
    return 0;
}

s32 fsOpen(char *path) {
    FsInfo info;
    s32 handle;
    s32 i;

    i = fsFind(path, &info);
    if (i < 0) {
        return i;
    }
    if (*path == '#') {
        path++;
        if (sndStrmSlots[3].busy != 0) {
            return -2;
        }
        handle = 3;
    } else {
        for (handle = 0; handle < 4; handle++) {
            if (sndStrmSlots[handle].busy == 0) {
                break;
            }
        }
    }
    if (handle < 4) {
        sndStrmSlots[handle].busy = 1;
        sndStrmSlots[handle].unk2 = 0;
        sndStrmSlots[handle].lba = info.lba;
        sndStrmSlots[handle].size = info.size;
        for (i = 0; path[i] != 0; i++) {
            sndStrmLastName[i] = path[i];
        }
        sndStrmLastName[i] = 0;
        sndStrmSlots[handle].position = 0;
    } else {
        handle = -2;
    }
    return handle;
}

s32 fsTell(u32 handle) {
    if (handle >= 4) {
        return -2;
    }
    if (sndStrmSlots[handle].busy != 0) {
        return sndStrmSlots[handle].position;
    }
    return -2;
}

s32 fsClose(u32 handle) {
    if (handle < 4 && sndStrmSlots[handle].busy != 0) {
        if (iopCommand(0x120, handle, 0, 0) == 0) {
            return -1;
        }
        sndStrmSlots[handle].size = 0;
        sndStrmSlots[handle].busy = 0;
        sndStrmFetchSlot = -0x10;
        return fsAvailable(handle, 0);
    }
    return -2;
}

s32 fsSeek(u32 handle, s32 sector) {
    if (handle >= 4) {
        return -2;
    }
    if (sndStrmSlots[handle].busy != 0) {
        if (sndStrmSlots[handle].size < sector << 11) {
            return -4;
        }
        sndStrmSlots[handle].position = sector;
        return sector;
    }
    return -2;
}

/* asks the IOP to read the next sectors into its buffer */
s32 fsRead(u32 handle, s32 sectors) {
    if (handle >= 4) {
        return -2;
    }
    if (sectors <= 0) {
        return -4;
    }
    if (sndStrmSlots[handle].busy == 0) {
        return -2;
    }
    if (sndStrmSlots[handle].size + 0x800 < (sndStrmSlots[handle].position + sectors) << 11) {
        return -4;
    }
    if (sndIopStatus->files[handle].state >= 2) {
        return -7;
    }
    if (iopCommand(0x101, handle, sndStrmSlots[handle].lba + sndStrmSlots[handle].position, sectors) == 0) {
        return -6;
    }
    sndStrmSlots[handle].position += sectors;
    return 0;
}

/* gives the IOP time before asking again */
static __inline__ void fsSpin(s32 loops) {
    s32 i;

    for (i = 0; i <= loops; i++) {
    }
}

s32 fsTransfer(s32 handle, u8 *destination, s32 sectors) {
    s32 result;

    result = fsStartTransfer(handle, destination, sectors);
    if (result >= 0) {
        for (;;) {
            fsSpin(0x9FFF);
            result = fsPumpTransfer(handle);
            if (result <= 0) {
                return result > -1 ? sectors : result;
            }
        }
    }
    return result;
}

s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors) {
    IopStatus *iop;
    u8 *source;
    s32 elapsed;
    s32 count;
    s32 bytes;

    if (handle >= 4 || sndStrmFetchSlot >= 0) {
        return -2;
    }
    if (fsTransferDone() == 0) {
        return -0xF;
    }
    iop = sndIopStatus;
    if (sndIopWaitSeq != 0) {
        elapsed = iop->count - sndIopWaitSeq;
        if (elapsed < -0x7FFF) {
            elapsed += 0x10000;
        }
        if ((u32)elapsed > 0x7FFF) {
            return -0xA;
        }
    }
    if (iop->files[handle].ready < sectors) {
        return -0xD;
    }
    if (sectors <= 0) {
        return -4;
    }
    source = iop->files[handle].buffer + (iop->files[handle].readAt << 11);
    count = iop->files[handle].capacity - iop->files[handle].readAt;
    if (count < sectors) {
        bytes = count << 11;
        sndStrmFetchWrapped = 1;
        sndStrmFetchRemain = sectors - count;
        sndStrmFetchDst2 = destination + bytes;
        sndStrmFetchCount = count;
    } else {
        count = sectors;
        sndStrmFetchWrapped = 0;
        sndStrmFetchCount = count;
        bytes = count << 11;
        sndStrmFetchRemain = 0;
        sndStrmFetchDst2 = 0;
    }
    if (fsFetch(source, destination, bytes) != 0) {
        return -0x100;
    }
    sndStrmFetchSlot = handle;
    return 0;
}

/* sequence number the status must have passed */
s32 fsUnused1(void) {
    return -0x2;
}

s32 fsUnused2(void) {
    return -0x2;
}

s32 fsAvailable(u32 arg0, FsBuffer *arg1) {
    s32 ret;
    s32 d;

    if (arg0 >= 4U) {
        return -2;
    }
    ret = sndIopStatus->files[arg0].ready;
    if (sndIopWaitSeq != 0) {
        d = sndIopStatus->count - sndIopWaitSeq;
        if (d < -0x7FFF) {
            d += 0x10000;
        }
        if ((u32)d > 0x7FFF) {
            ret = 0;
        }
    }
    if (arg1 != ((void *)0)) {
        arg1->ready = ret;
        arg1->unk4 = 0;
        arg1->buffer = sndIopStatus->files[arg0].buffer;
        arg1->writeAt = sndIopStatus->files[arg0].writeAt;
        arg1->capacity = sndIopStatus->files[arg0].capacity;
    }
    return ret;
}

s32 fsUnused3(void) {
    return -0x2;
}

/* gives the IOP back sectors without copying them */
s32 fsSkip(u32 handle, s32 sectors) {
    if (handle >= 4) {
        return -2;
    }
    if (sndIopStatus->files[handle].ready < sectors) {
        sectors = sndIopStatus->files[handle].ready;
    }
    iopCommand(0x110, handle, sectors, 0);
    return sectors;
}

/* 1 while the copy is running, 2 when the second part of a wrapped one starts,
   0 when done */
s32 fsPumpTransfer(u32 handle) {
    s32 i;

    if (handle >= 4) {
        return -2;
    }
    if (handle != sndStrmFetchSlot) {
        return -8;
    }
    if (fsTransferDone() != 1) {
        return 1;
    }
    if (sndStrmFetchWrapped != 0) {
        sndIopWaitSeq = sndIopCmdSeq;
        while (iopCommand(0x110, sndStrmFetchSlot, sndStrmFetchCount, 1) == 0) {
            iopUpdate();
            for (i = 399; --i >= 0;) {
            }
        }
        if (fsFetch(sndIopStatus->files[handle].buffer, sndStrmFetchDst2, sndStrmFetchRemain << 11) != 0) {
            return -0x101;
        }
        sndStrmFetchWrapped = 0;
        sndStrmFetchCount = sndStrmFetchRemain;
        return 2;
    }
    sndIopWaitSeq = sndIopCmdSeq;
    while (iopCommand(0x110, sndStrmFetchSlot, sndStrmFetchCount, 0) == 0) {
        iopUpdate();
        for (i = 399; --i >= 0;) {
        }
    }
    sndStrmFetchSlot = -0x10;
    return 0;
}

s32 fsWrite(s32 arg0, s32 arg1, s32 arg2) {
    s32 d;
    s16 a1;
    s16 a3;
    s32 n;

    d = sndIopStatus->count - sndStrmUploadSeq;
    if (d < -0x7FFF) {
        d += 0x10000;
    }
    if (d < 0) {
        return -0xA;
    }
    if (fsPumpWrite(sndStrmUploadSeq) != 0) {
        return -1;
    }
    if (sndStrmUploadSeq == 0) {
        return -0xB;
    }
    a1 = sndIopStatus->files[arg0].writeAt;
    if (sndStrmUploadLastOfs == a1) {
        return -0xC;
    }
    a3 = sndIopStatus->files[arg0].capacity;
    sndStrmUploadSeq = 0;
    n = sndIopStatus->files[arg0].ready + arg2;
    if (a3 < n) {
        return -3;
    }
    n = a3 - a1;
    sndStrmUploadDmaDesc.data = arg1;
    sndStrmUploadLastOfs = a1;
    sndStrmUploadRemain = 0;
    sndStrmUploadDmaDesc.addr = sndIopStatus->files[arg0].buffer + (a1 << 11);
    if (n < arg2) {
        arg2 -= n;
        sndStrmUploadSrc2 = (u8 *)(arg1 + (n << 11));
        sndStrmUploadRemain = arg2;
    }
    sndStrmUploadDmaDesc.size = arg2 << 11;
    sndStrmUploadDmaDesc.mode = 0;
    sndStrmUploadDmaId = SifSetDma(&sndStrmUploadDmaDesc, 1);
    if (sndStrmUploadDmaId == 0) {
        return -2;
    }
    sndStrmUploadSlot = arg0;
    sndStrmUploadCount = arg2;
    return arg2;
}

s32 fsPumpWrite() {
    if (sndStrmUploadRemain > 0) {
        if (sndStrmUploadDmaId != 0) {
            if (SifDmaStat(sndStrmUploadDmaId) < 0) {
                if (iopCommand(0x160, sndStrmUploadSlot, sndStrmUploadCount, 0) <= 0) {
                    return -3;
                }
                sndStrmUploadDmaDesc.data = (u32) sndStrmUploadSrc2;
                sndStrmUploadSeq = sndIopCmdSeq;
                sndStrmUploadDmaDesc.addr = sndIopStatus->files[sndStrmUploadSlot].buffer;
                sndStrmUploadDmaDesc.size = sndStrmUploadRemain << 11;
                sndStrmUploadDmaDesc.mode = 0;
                sndStrmUploadDmaId = SifSetDma(&sndStrmUploadDmaDesc, 1);
                if (sndStrmUploadDmaId == 0) {
                    return -2;
                }
                sndStrmUploadRemain = 0;
                sndStrmUploadCount = 0;
            }
        }
    } else {
        if (sndStrmUploadDmaId == 0) {
            return 0;
        }
        if (SifDmaStat(sndStrmUploadDmaId) >= 0) {
            return 1;
        }
        if (iopCommand(0x160, sndStrmUploadSlot, sndStrmUploadCount, 0) <= 0) {
            return -4;
        }
        sndStrmUploadDmaId = 0;
        sndStrmUploadSeq = sndIopCmdSeq;
        return 0;
    }
    return 1;
}

s32 fsUnused4(void) {
    return 0;
}

s32 fsUnused5(void) {
    return 0;
}
