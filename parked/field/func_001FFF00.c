/* score 2282. A tag constant is kept in a saved register, the original loads it each time. */
#include "common.h"

typedef struct Chunk {
    u32 tag;
    void *data;
    u32 pad;
} Chunk;

typedef struct Line {
    s32 frame;
    void *unk4;
    void *unk8;
    s32 unkC;
} Line;

typedef struct Track {
    u8 pad0[0xC];
    Line *lines;
} Track;

typedef struct Model {
    u8 pad0[0x24];
    struct {
        u8 pad0[0x3C];
        Track *track;
    } *model;
} Model;

Model *PartyGetMemberById(s32);
Track *MdlPoolGetModel(void);
void *MdlPoolAllocQwords(s32);

#define TAG_HEAD 0x44485047
#define TAG_TRACK 0x4C58494D
#define TAG_LINE 0x4D444D4E
#define TAG_NAME 0x4D53534E
#define TAG_END 0x544D4147

/* Reads a scene's tracks and their lines from its chunks. */
void func_001FFF00(Chunk *c, Chunk *end) {
    Track *track;
    s32 n;
    s32 i;
    u8 *times;

    while (c->tag != TAG_HEAD) {
        c++;
    }
    while (c < end) {
        if (c->tag == TAG_HEAD) {
            if (*(s32 *)c->data > 0) {
                return;
            }
            c++;
        } else if (c->tag == TAG_TRACK) {
            u8 *p = c->data;
            u8 id;
            u8 name;

            i = 0;
            n = 0;
            id = *p++;
            name = *p++;
            times = p;
            if (id & 0x80) {
                Model *m;

                track = 0;
                m = PartyGetMemberById(id & 0x7F);
                if (m != 0) {
                    n = 0x10;
                    track = m->model->track;
                }
            } else {
                track = MdlPoolGetModel();
                if (name != 0) {
                    track->lines = MdlPoolAllocQwords(name);
                }
            }
            c++;
        } else if (c->tag == TAG_LINE) {
            Line *l = 0;
            void *data = c->data;
            u8 t = times[i];

            i++;
            if (track != 0) {
                l = &track->lines[n];
                n++;
                l->frame = t;
                l->unk4 = data;
                l->unk8 = 0;
                l->unkC = 0;
            }
            c++;
            if (c->tag == TAG_NAME) {
                if (l != 0) {
                    l->unk8 = c->data;
                }
                c++;
            }
            if (l != 0) {
                l++;
                l->unk4 = 0;
                l->frame = 0;
            }
        } else if (c->tag == TAG_END) {
            c++;
        }
    }
}
