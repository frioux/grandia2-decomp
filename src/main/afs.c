/* Archives (AFS): loading a table of contents and reading the files in it. */
#include "afs.h"

extern s32 gAfsNeedsReset;

extern void *memset(void *memory, s32 value, u32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern char *strcpy(char *destination, const char *source);
extern s32 gdFsGetStat(GdFsFile *file);
extern s32 gdFsSeek(GdFsFile *file, s32 sectors, s32 origin);
extern s32 gdFsStop(GdFsFile *file);
extern s32 gdFsReqDrvRead(GdFsFile *file);
extern s32 gdFsReqRd32(GdFsFile *file);

void func_00251F68(void) {
}

void afsClose(AfsStream *stream) {
    if (stream != 0) {
        gdFsClose(gAfsPartitions[stream->partition].file);
        stream->used = 0;
    }
}

void func_00251FB8(void) {
}

void func_00251FC0(void) {
}

void func_00251FC8(void) {
}

s32 afsGetSize(AfsStream *stream) {
    return stream->size;
}

s32 afsGetSectors(AfsStream *stream) {
    return stream->sectors;
}

void func_00251FE0(void) {
}

void func_00251FE8(void) {
}

s32 afsGetPartitionState(s32 partition) {
    return gAfsPartitions[partition].tocSize;
}

/* 1 idle, 2 reading, 3 done, 4 failed, from the file's state. */
s32 afsGetState(AfsStream *stream) {
    switch (gdFsGetStat(gAfsPartitions[stream->partition].file)) {
    case 1:
        stream->state = 0;
        return 3;
    case 0:
        stream->state = 0;
        return 1;
    case 2:
        stream->state = 2;
        return 2;
    case -25:
    case 5:
    default:
        stream->state = 4;
        return 4;
    }
}

void afsReset(void) {
    memset(gAfsPartitions, 0, sizeof(gAfsPartitions));
    memset(gAfsHandles, 0, sizeof(gAfsHandles));
}

/* Load an archive's table of contents. */
s32 afsLoadPartition(s32 partition, const char *name, s32 unused, s32 count) {
    u8 *buffer;

    if (gAfsNeedsReset != 0) {
        afsReset();
        gAfsNeedsReset = 0;
    }
    if (gAfsPartitions[partition].toc != 0) {
        memFree(gAfsPartitions[partition].toc);
    }
    strcpy(gAfsPartitions[partition].name, name);
    gAfsPartitions[partition].file = gdFsOpen(name, 0);
    if (gAfsPartitions[partition].file == 0) {
        return -1;
    }
    gAfsPartitions[partition].tocSize = count * 8 + 0x10;
    buffer = memAlloc(((count * 8 + 0x80F) >> 11 << 11) + 0x800);
    if (gdFsRead(gAfsPartitions[partition].file, (gAfsPartitions[partition].tocSize + 0x7FF) >> 11, buffer) != 0) {
        memFree(buffer);
        gdFsClose(gAfsPartitions[partition].file);
        return -1;
    }
    {
        GdFsDir *dir = &gAfsPartitions[partition].dir;
        *dir = *gAfsPartitions[partition].file->owner->dir;
    }
    gdFsClose(gAfsPartitions[partition].file);
    gAfsPartitions[partition].toc = memAlloc(gAfsPartitions[partition].tocSize);
    memcpy(gAfsPartitions[partition].toc, buffer, gAfsPartitions[partition].tocSize);
    memFree(buffer);
    gAfsPartitions[partition].count = count;
    return 0;
}

/* Opens a file that is in no archive, in a partition of its own. */
AfsStream *afsOpenByName(const char *name) {
    AfsStream *stream = gAfsHandles;
    s32 i;
    s32 partition;

    for (i = 0; i < AFS_STREAMS; i++, stream++) {
        if (!stream->used) {
            break;
        }
    }
    if (i >= AFS_STREAMS) {
        while (1) {
        }
    }
    partition = i + 0x100;
    strcpy(gAfsPartitions[partition].name, name);
    {
        GdFsFile *file = gdFsOpen(gAfsPartitions[partition].name, 0);
        GdFsFile **kept = &gAfsPartitions[partition].file;

        *kept = file;
        do { /* matching quirk */
            if (file != 0) {
                *(&gAfsPartitions[partition].dir) = *(*kept)->owner->dir;
                stream->used = 1;
                stream->state = 0;
                stream->file = *kept;
                stream->size = stream->file->size;
                stream->partition = partition;
                stream->position = 0;
                stream->sectors = (stream->size + 0x7FF) >> 11;
                return stream;
            }
        } while (0);
    }
    return 0;
}

/* Opens file `entry` of the archive in `partition`. */
AfsStream *afsOpen(s32 partition, s32 entry) {
    AfsStream *stream;
    s32 i;

    if (gAfsPartitions[partition].toc != 0 && entry < gAfsPartitions[partition].toc->count) {
        GdFsFile *file = gdFsOpen(gAfsPartitions[partition].name, &gAfsPartitions[partition].dir);

        gAfsPartitions[partition].file = file;
        if (file != 0) {
            if (gdFsSeek(file, (gAfsPartitions[partition].toc->entries[entry].offset + 0x7FF) >> 11, 0) != 0) {
                gdFsClose(gAfsPartitions[partition].file);
                return 0;
            }
            for (i = 0, stream = gAfsHandles; i < AFS_STREAMS; i++, stream++) {
                if (!stream->used) {
                    break;
                }
            }
            if (i >= AFS_STREAMS) {
                for (;;) {
                }
            }
            stream->used = 1;
            stream->state = 0;
            stream->size = gAfsPartitions[partition].toc->entries[entry].size;
            stream->partition = partition;
            stream->file = gAfsPartitions[partition].file;
            stream->sectors = (stream->size + 0x7FF) >> 11;
            stream->position = 0;
            return stream;
        }
    }
    return 0;
}

/* Starts reading the open file, as one request or in pieces. */
void afsRead(AfsStream *stream, s32 sectors, s32 pieces) {
    stream->state = 2;
    if (pieces != 0) {
        gdFsReqRd32(gAfsPartitions[stream->partition].file);
        NO_TAIL_CALL();
        return;
    }
    gdFsReqDrvRead(gAfsPartitions[stream->partition].file);
    NO_TAIL_CALL();
}

void func_00252678(void) {
}

void func_00252680(void) {
}

void afsStop(AfsStream *stream) {
    gdFsStop(gAfsPartitions[stream->partition].file);
    stream->state = 1;
}
