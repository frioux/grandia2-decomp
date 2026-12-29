#ifndef FIELD_CHUNK_H
#define FIELD_CHUNK_H

/* files made of chunks: a tag, a size and the data, perhaps followed by a
 * "POF0" chunk of the places in it that hold offsets into it */

#define FILE_CHUNK_POF0 0x30464F50

typedef struct {
    s32 id;
    s32 *data;
    s32 size;
} FileChunkEntry;

typedef struct {
    s32 count;
    FileChunkEntry entries[1];
} FileChunkTable;

/* lists the chunks and turns their offsets into pointers */
extern s32 FileChunkParse(s32 *file, s32 length, FileChunkTable *table);
extern s32 FileChunk8Relocate(s32 *file, s32 length);
/* lists the chunks only */
extern s32 FileChunk8List(s32 *file, s32 length, FileChunkTable *table);
extern void FilePof0Apply(s32 *base, u8 *pof0, s32 size);

#endif
