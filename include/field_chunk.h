#ifndef FIELD_CHUNK_H
#define FIELD_CHUNK_H

/* files made of chunks: a tag, a size and the data, perhaps followed by a
 * "POF0" chunk of the places in it that hold offsets into it */

#define FILE_CHUNK_POF0 0x30464F50

/* the chunks of a file of models: for each model NJCM, with GIXL before it and
 * _MCS after it; DMMY takes the place of a model that is not there */
#define FILE_CHUNK_NJCM 0x4D434A4E /* a model's tree */
#define FILE_CHUNK_GIXL 0x4C584947 /* the global indices of its textures */
#define FILE_CHUNK_MCS  0x5F53434D /* its ModelPartOptions */
#define FILE_CHUNK_DMMY 0x594D4D44
/* after a model, its motions */
#define FILE_CHUNK_NMDM 0x4D444D4E /* a motion */
#define FILE_CHUNK_NSSM 0x4D53534E /* its shape motion */
#define FILE_CHUNK_GAMT 0x544D4147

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
