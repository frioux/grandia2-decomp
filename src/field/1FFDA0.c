#include "common.h"

/* One chunk of a loaded file. */
/* One chunk of a textures file. */
typedef struct {
    u32 tag;
    void *data;
    u32 size;
} FieldChunk;

typedef struct {
    u8 pad0[0x14];
    u16 *motion;
    void *texlist;
} FieldModel;

extern void MdlPoolSelect(void *);
extern s32 TexListCreate(void *);
extern FieldModel *MdlPoolAddModel(void *, s32);
extern s32 MdlFileLoadTracks(FieldChunk *, FieldChunk *);

s32 FieldMapPoolSetup(void *context, s32 *list) {
    FieldChunk *chunk = (FieldChunk *) (list + 1);
    void *texlist = NULL;
    s32 textures;
    FieldModel *model;
    FieldChunk *end;

    MdlPoolSelect(context);
    end = chunk + list[0];
    textures = 0;
    while (chunk < end) {
        if (chunk->tag == 0x48444443) {
            chunk++;
        } else if (chunk->tag == 0x4C584947) {
            void *data = chunk->data;
            chunk++;
            textures = TexListCreate(data);
            texlist = data;
        } else if (chunk->tag == 0x4D434A4E) {
            void *data = chunk->data;
            chunk++;
            model = MdlPoolAddModel(data, textures);
            textures = 0;
            model->texlist = texlist;
            texlist = NULL;
        } else if (chunk->tag == 0x5F53434D) {
            u16 *motion = chunk->data;
            if (*motion == 0) {
                model->motion = NULL;
            } else {
                model->motion = motion;
            }
            chunk++;
        } else if (chunk->tag == 0x44485047) {
            break;
        }
    }
    MdlFileLoadTracks(chunk, end);
    return 0;
}
