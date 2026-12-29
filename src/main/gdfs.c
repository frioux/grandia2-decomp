/*
 * The GD file system calls of the Dreamcast library, over the disc driver in
 * fs.h: a table of open files, a current directory and reads that advance a
 * step a call of gdFsGetStat.
 */
#include "fs.h"
#include "sce_cd.h"
#include "system.h"

extern char D_003FBDA8[]; /* the one directory whose file names are built in */
extern char *gdFsDirFileNames[];

extern char *strchr(const char *s, int c);
extern char *strcat(char *destination, const char *source);
extern int strcmp(const char *a, const char *b);
extern void FlushCache(s32 mode);
extern void fsInit();
extern s32 fsOpen(char *path);
extern s32 fsClose(s32 handle);
extern s32 fsFind(char *path, FsInfo *info);
extern s32 fsSeek(s32 handle, s32 sector);
extern s32 fsRead(s32 handle, s32 sectors);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsDiscStatus(DiscStatus *status);
extern void iopBusyWait(void);
extern void iopUpdate(void);

/* the current directory's path */
char *gdFsGetCurrentDir(void) {
    return gdFsWork->dir->entries[0].name;
}

s32 gdFsChangeDir(const char *path) {
    if (strchr(path, '\\') != 0) {
        char *dst = gdFsWork->dir->entries[0].name;

        strcpy(dst, strchr(path, '\\') + 1);
        strcat(gdFsWork->dir->entries[0].name, STR_003FAC70);
    } else {
        strcpy(gdFsWork->dir->entries[0].name, path);
        strcat(gdFsWork->dir->entries[0].name, STR_003FAC70);
    }
    return 0;
}

void func_00254D88(void) {
}

void gdFsClose(GdFsFile *file) {
    s32 i;

    for (i = 0; i < gdFsWork->count; i++) {
        if (gdFsWork->files[i].open != 0 && file == &gdFsWork->files[i]) {
            while (fsClose(file->handle) < 0) {
            }
            gdFsWork->files[i].open = 0;
            break;
        }
    }
}

GdFsDir *gdFsCreateDirhn(GdFsDir *dir, s32 capacity) {
    dir->capacity = capacity;
    return dir;
}

void func_00254E50(void) {
}

void func_00254E58(void) {
}

void func_00254E60(void) {
}

void func_00254E68(void) {
}

void func_00254E70(void) {
}

void func_00254E78(void) {
}

void func_00254E80(void) {
}

void gdFsEntryErrFunc(void) {
}

void func_00254E90(void) {
}

void func_00254E98(void) {
}

void gdFsExecServer(void) {
    iopUpdate();
}

void gdFsFinish(void) {
}

void func_00254EB0(void) {
}

/* The drive's state in the Dreamcast's codes. */
s32 gdFsGetDrvStat(void) {
    u8 status[32];
    s32 state;

    while ((state = fsDiscStatus((DiscStatus *)status)) == SCECdStatShellOpen) {
        iopBusyWait();
        iopUpdate();
    }
    switch (state) {
    case SCECdStatPause:
        return GDD_DRVSTAT_PAUSE;
    case SCECdStatSeek:
        return GDD_DRVSTAT_SEEK;
    case SCECdStatShellOpen:
        return GDD_DRVSTAT_OPEN;
    case SCECdStatEmg:
        return GDD_DRVSTAT_ERROR;
    case SCECdStatStop:
        return GDD_DRVSTAT_STANDBY;
    default:
        return GDD_DRVSTAT_BUSY;
    }
}

void func_00254F50(void) {
}

void func_00254F58(void) {
}

s32 gdFsGetFileSctSize(GdFsFile *file, s32 *sectors) {
    *sectors = file->sectors;
    return 1;
}

s32 gdFsGetFileSize(GdFsFile *file, s32 *size) {
    *size = file->size;
    return 1;
}

void gdFsGetNumRd(void) {
}

/* The file's state; a pending gdFsReqRd32 is moved on first. */
s32 gdFsGetStat(GdFsFile *file) {
    s32 ready;
    s32 got;

    if (file->state == GDFS_STAT_READING && file->buffer != 0) {
        iopBusyWait();
        iopUpdate();
        ready = fsAvailable(file->handle, 0);
        if (ready != 0) {
            FlushCache(0);
            got = fsTransfer(file->handle, file->buffer, ready);
            if (got != ready) {
                return GDFS_STAT_ERROR;
            }
            file->done += got;
            file->buffer += got << 11;
        }
        if (file->done == file->requested) {
            file->state = GDFS_STAT_IDLE;
            file->requested = 0;
            file->done = 0;
            return GDFS_STAT_DONE;
        }
    } else if (file->state == GDFS_STAT_DONE) {
        file->state = GDFS_STAT_IDLE;
        return GDFS_STAT_DONE;
    }
    return file->state;
}

void gdFsGetSysHn(void) {
}

void func_00255090(void) {
}

s32 gdFsGetTransStat(void) {
    return 0;
}

s32 gdFsGetReadingFile(void) {
    if (gdFsReading != 0) {
        return (s32)gdFsWork->current;
    }
    return 0;
}

/* Sets up the table of `count` open files at `work` and the root directory. */
s32 gdFsInit(s32 count, GdFsWork *work, s32 entries, GdFsDir *dir) {
    u8 status[0x20];
    u8 scratch[0xC000];
    s32 i;
    s32 state;

    u8 *slots;

    slots = (u8 *)dir->entries;
    fsInit(slots + (entries / 2) * sizeof(GdFsDirEntry), scratch, STR_003FAD08);
    memset(work, 0, count * sizeof(GdFsFile) + 0x10F4);
    work->count = count;
    work->unk38 = 1;
    dir->capacity = entries;
    work->dir = dir;
    gdFsWork = work;
    for (i = 0; i < count; i++) {
        gdFsWork->files[i].owner = gdFsWork;
    }
    gdFsReading = 0;
    gdFsChangeDir(STR_003FAD10);
    while ((state = fsDiscStatus((DiscStatus *)status)) == SCECdStatShellOpen) {
        iopBusyWait();
        iopUpdate();
    }
    switch (state) {
    case SCECdStatShellOpen:
        return -0x17; /* the library's error codes */
    case SCECdStatEmg:
    default:
        return -2;
    case SCECdStatStop:
    case SCECdStatPause:
    case SCECdStatSeek:
        return 0;
    }
}

void func_00255230(void) {
}

void func_00255238(void) {
}

/* Fills a directory in; only the one built-in directory has names. */
s32 gdFsLoadDir(const char *path, GdFsDir *dir) {
    s32 i;

    if (strchr(path, '\\') != 0) {
        strcpy(dir->entries[0].name, strchr(path, '\\') + 1);
    } else {
        strcpy(dir->entries[0].name, path);
    }
    strcat(dir->entries[0].name, STR_003FAC70);
    dir->used = 1;
    if (strcmp(dir->entries[0].name, D_003FBDA8) == 0) {
        for (i = 0; i < 0x100; i++) {
            strcpy(dir->entries[i + 1].name, gdFsDirFileNames[i]);
            dir->used++;
        }
    }
    return 0;
}

void func_00255328(void) {
}

/* Open a file by name in the given directory and describe it. */
GdFsFile *gdFsOpen(const char *name, GdFsDir *dir) {
    char path[0x90];
    FsInfo info;
    s32 i;

    for (i = 0; i < gdFsWork->count; i++) {
        if (gdFsWork->files[i].open == 0) {
            break;
        }
    }
    if (i >= gdFsWork->count) {
        for (;;) {
        }
    }
    if (dir != 0) {
        strcpy(path, dir->entries[0].name);
    } else if (strcmp(gdFsWork->dir->entries[0].name, STR_003FAC70) != 0) {
        strcpy(path, gdFsWork->dir->entries[0].name);
    } else {
        path[0] = 0;
    }
    strcat(path, name);
    while ((gdFsWork->files[i].handle = fsOpen(path)) < 0) {
        iopBusyWait();
        iopUpdate();
    }
    fsFind(path, &info);
    gdFsWork->current = &gdFsWork->files[i];
    gdFsWork->current->open = 1;
    gdFsWork->current->size = info.size;
    gdFsWork->current->sectors = (info.size + 0x7FF) >> 11;
    gdFsWork->current->position = 0;
    gdFsWork->current->requested = 0;
    gdFsWork->current->done = 0;
    gdFsWork->current->state = GDFS_STAT_IDLE;
    while (fsAvailable(gdFsWork->current->handle, 0) != 0) {
        iopBusyWait();
        iopUpdate();
    }
    return gdFsWork->current;
}

void func_00255530(void) {
}

s32 gdFsReading;

/* Reads the sectors and waits for them. */
s32 gdFsRead(GdFsFile *file, s32 sectors, void *out) {
    s32 got;
    u8 *at;
    s32 n;
    while (fsRead(file->handle, sectors) != 0) {
        iopBusyWait();
        iopUpdate();
    }
    file->requested = sectors;
    file->done = 0;
    file->state = GDFS_STAT_SYNC_READ;
    gdFsReading = 1;
    at = out;
    for (got = 0; got < sectors;) {
        iopBusyWait();
        iopUpdate();
        n = fsAvailable(file->handle, 0);
        if (n != 0) {
            FlushCache(0);
            while (fsTransfer(file->handle, at, n) != n) {
                iopBusyWait();
                iopUpdate();
            }
            file->done += n;
            got += n;
            at += n << 11;
        }
    }
    gdFsReading = 0;
    file->state = GDFS_STAT_IDLE;
    return 0;
}

void func_00255670(void) {
}

void func_00255678(void) {
}

/* Has the drive read ahead, with nowhere to put it yet. */
s32 gdFsReqDrvRead(GdFsFile *file, s32 sectors) {
    while (fsRead(file->handle, sectors) != 0) {
        iopBusyWait();
        iopUpdate();
    }
    file->buffer = (u8 *)(file->done = 0);
    file->requested = sectors;
    file->state = GDFS_STAT_READING;
    return sectors;
}

/* Starts a read that gdFsGetStat completes. */
s32 gdFsReqRd32(GdFsFile *file, s32 sectors, void *buffer) {
    while (fsRead(file->handle, sectors) != 0) {
        iopBusyWait();
        iopUpdate();
    }
    file->buffer = buffer;
    file->state = GDFS_STAT_READING;
    file->requested = sectors;
    file->done = 0;
    return sectors;
}

/* Moves to a sector of the file. */
s32 gdFsSeek(GdFsFile *file, s32 offset, s32 whence) {
    long size;
    s32 pos;

    if (file->open == 0) {
        return -0xA;
    }
    switch (whence) {
    case GDD_SEEK_SET:
        pos = offset;
        break;
    case GDD_SEEK_CUR:
        pos = file->position + offset;
        break;
    case GDD_SEEK_END:
        pos = (file->size - offset) - 1;
        break;
    default:
        return -0x10;
    }
    if (pos < 0) {
        return -0x11;
    }
    size = file->size;
    if (pos >= size) {
        return -0x11;
    }
    while (pos != fsSeek(file->handle, pos)) {
        iopBusyWait();
        iopUpdate();
    }
    return 0;
}

void gdFsSetDir(GdFsDir *dir) {
    memcpy(gdFsWork->dir->entries, dir->entries, dir->capacity * sizeof(GdFsDirEntry));
}

/* matching quirk: declared to return something and does not; with void,
 * afsStop orders its store otherwise */
s32 gdFsStop(GdFsFile *file) {
    file->state = GDFS_STAT_IDLE;
}

void func_00255868(void) {
}

void func_00255870(void) {
}
