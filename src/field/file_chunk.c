/*
 * The chunked files: splitting one into its chunks and fixing up the pointers
 * inside.
 */

#include "common.h"
#include "field_chunk.h"

s32 FileChunkParse(s32 *buf, s32 len, FileChunkTable *table) {
    s32 *end;
    s32 count;
    s32 id;
    s32 size;
    s32 *next;
    s32 offsetsSize;
    u8 *offsets;

    end = (s32 *)((u8 *)buf + len);
    count = 0;
    while (buf < end) {
        id = *buf++;
        size = *buf;
        buf++;
        if (id == 0) {
            break;
        }
        next = (s32 *)((u8 *)buf + size);
        offsets = (u8 *)(next + 2);
        table->entries[count].id = id;
        table->entries[count].data = buf;
        table->entries[count].size = size;
        count++;
        offsetsSize = next[1];
        if (next[0] == FILE_CHUNK_POF0) {
            FilePof0Apply(buf, offsets, offsetsSize);
            buf = (s32 *)((u8 *)next + (offsetsSize + 8));
        } else {
            buf = next;
        }
    }
    table->count = count;
    return 0;
}

s32 FileChunk8Relocate(s32 *p, s32 len) {
    s32 *end;
    s32 tag;
    s32 size;
    s32 offsetsSize;
    s32 *next;
    u8 *offsets;

    end = (s32 *)((u8 *)p + len);
    while (p < end) {
        tag = *p++;
        size = *p++;
        if (tag == 0) {
            break;
        }
        next = (s32 *)((u8 *)p + size);
        offsets = (u8 *)(next + 2);
        offsetsSize = next[1];
        if (next[0] == FILE_CHUNK_POF0) {
            FilePof0Apply(p, offsets, offsetsSize);
            p = (s32 *)((u8 *)next + (offsetsSize + 8));
        } else {
            p = next;
        }
    }
    return 0;
}

s32 FileChunk8List(s32 *p, s32 length, FileChunkTable *table) {
    s32 *end = (s32 *)((u8 *)p + length);
    s32 count = 0;
    while (p < end) {
        s32 id = *p++;
        s32 size = *p++;
        if (id == 0) {
            break;
        }
        if (id != FILE_CHUNK_POF0) {
            table->entries[count].id = id;
            table->entries[count].data = p;
            count++;
        }
        p = (s32 *)((u8 *)p + size);
    }
    table->count = count;
    return 0;
}

/* Adds the base to the words the list points out. An entry says how many words on
 * the next one is, in 6, 14 or 30 bits by its top two. */
void FilePof0Apply(s32 *base, u8 *p, s32 size) {
    u8 *end;
    u8 first;
    u32 code;
    s32 offset;
    s32 *ptr;
    s32 step;

    first = *p;
    code = first;
    offset = 0;
    if (code == 0) {
        return;
    }
    end = p + size;
    /* matching quirk: a goto, for the compiler takes the switch's constants out of a loop; while, do and for
     * did not match, 18 forms */
loop:
    if (p < end) {
        switch (code & 0xC0) {
        case 0x40:
            offset += code & 0x3F;
            ptr = &base[offset];
            if (*ptr != 0) {
                *ptr += (s32)base;
            }
            p += 1;
            break;
        case 0x80:
            step = ((code & 0x3F) << 8) + p[1];
            offset += step;
            ptr = &base[offset];
            if (*ptr != 0) {
                *ptr += (s32)base;
            }
            p += 2;
            break;
        case 0xC0:
            step = (((code & 0x3F) << 24) + p[3]) + ((p[2] << 8) + (p[1] << 16));
            offset += step;
            ptr = &base[offset];
            if (*ptr != 0) {
                *ptr += (s32)base;
            }
            p += 4;
            break;
        }
        code = *p;
        if (code != 0) {
            goto loop;
        }
    }
}
