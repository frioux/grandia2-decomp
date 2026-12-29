/* the loader of a model file's chunks: the disc keeps the converter's result in a1, which nothing seen reads. */
#include "common.h"

/* One chunk of a loaded file. */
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
extern s32 func_00234278(void *);
extern FieldModel *VuMtxMul(void *);
extern void func_001FFF00(FieldChunk *, FieldChunk *);

s32 func_001FFDA0(void *context, s32 *list) {
    FieldChunk *chunk = (FieldChunk *) (list + 1);
    void *texlist = NULL;
    FieldModel *model;
    FieldChunk *end;

    MdlPoolSelect(context);
    end = chunk + list[0];
    while (chunk < end) {
        if (chunk->tag == 0x48444443) {
            chunk++;
        } else if (chunk->tag == 0x4C584947) {
            texlist = chunk->data;
            func_00234278(texlist);
            chunk++;
        } else if (chunk->tag == 0x4D434A4E) {
            model = VuMtxMul(chunk->data);
            chunk++;
            model->texlist = texlist;
            texlist = NULL;
        } else if (chunk->tag == 0x5F53434D) {
            u16 *motion = chunk->data;

            if (*motion != 0) {
                model->motion = motion;
            } else {
                model->motion = NULL;
            }
            chunk++;
        } else if (chunk->tag == 0x44485047) {
            break;
        }
    }
    func_001FFF00(chunk, end);
    return 0;
}
