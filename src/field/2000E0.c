#include "common.h"
#include "slots.h"

typedef struct Chunk {
    u32 tag;
    u8 *data;
    u32 pad;
} Chunk;

typedef struct Data {
    s32 count;
    Chunk chunks[1];
} Data;

typedef struct Track {
    u8 pad0[0x10];
    void *name;
} Track;

Track *MdlPoolGetModel(s32);
void *MdlPoolAllocQwords(s32);

/* Gives each track of a scene the longest of the names used for it. */
void FieldMapChunksSetup(Data *d) {
    s32 max;
    Chunk *c;
    Chunk *end;
    u8 *len;
    s32 i;

    c = d->chunks;
    end = c + d->count;
    len = (*(u8 *(**)(s32))memAllocSlot)(0x400);
    {
        u8 *p = len + 0xFF;

        for (i = 0xFF; i >= 0; i--) {
            *p-- = 0;
        }
    }
    while (c < end) {
        if (c->tag == 0x48444443) {
            c++;
        }
        if (c->tag == 0x44485047) {
            c++;
        }
        if (c->tag == 0x4D444D4E) {
            c++;
        }
        if (c->tag == 0x4D53534E) {
            c++;
        }
        if (c->tag == 0x544D4147) {
            c++;
        }
        if (c->tag == 0x4C58494D) {
            u8 *p = c->data;
            s32 id = p[0];
            s32 name = p[1];

            if (max < id) {
                max = id;
            }
            if (len[id] < name) {
                len[id] = name;
            }
            c++;
        }
    }
    if (max >= 0) {
        for (i = 0; i <= max; i++) {
            if (!(i & 0x80)) {
                Track *t = MdlPoolGetModel(i);

                if (t != 0) {
                    if (len[i] != 0) {
                        t->name = MdlPoolAllocQwords(len[i]);
                    } else {
                        t->name = 0;
                    }
                }
            }
        }
    }
    memFree(len);
}
