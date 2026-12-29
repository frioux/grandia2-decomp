/*
 * The chunked files: splitting one into its chunks and fixing up the pointers
 * inside.
 */

#include "common.h"
#include "field_chunk.h"

void FilePof0Apply(s32 *base, u8 *p, s32 size);

s32 FileChunkParse(s32 *buf, s32 len, FileChunkTable *tbl) {
    s32 *end;
    s32 n;
    s32 id;
    s32 size;
    s32 *q;
    s32 relsize;
    u8 *rel;

    end = (s32 *)((u8 *)buf + len);
    n = 0;
    while (buf < end) {
        id = *buf++;
        size = *buf;
        buf += 1;
        if (id == 0) {
            break;
        }
        q = (s32 *)((u8 *)buf + size);
        rel = (u8 *)(q + 2);
        tbl->entries[n].id = id;
        tbl->entries[n].data = buf;
        tbl->entries[n].size = size;
        n++;
        relsize = q[1];
        if (q[0] == FILE_CHUNK_POF0) {
            FilePof0Apply(buf, rel, relsize);
            buf = (s32 *)((u8 *)q + (relsize + 8));
        } else {
            buf = q;
        }
    }
    tbl->count = n;
    return 0;
}

s32 FileChunk8Relocate(s32 *p, s32 len) {
    s32 *end;
    s32 tag;
    s32 size;
    s32 qsize;
    s32 *q;
    s32 *qd;

    end = (s32 *)((u8 *)p + len);
    while (p < end) {
        tag = *p++;
        size = *p++;
        if (tag == 0) {
            break;
        }
        q = (s32 *)((u8 *)p + size);
        qd = q + 2;
        qsize = q[1];
        if (q[0] == FILE_CHUNK_POF0) {
            FilePof0Apply(p, qd, qsize);
            p = (s32 *)((u8 *)q + (qsize + 8));
        } else {
            p = q;
        }
    }
    return 0;
}

s32 FileChunk8List(s32 *p, s32 size, FileChunkTable *d) {
    s32 *end = (s32 *)((u8 *)p + size);
    s32 n = 0;
    while (p < end) {
        s32 id = *p++;
        s32 len = *p++;
        if (id == 0) {
            break;
        }
        if (id != FILE_CHUNK_POF0) {
            d->entries[n].id = id;
            d->entries[n].data = p;
            n++;
        }
        p = (s32 *)((u8 *)p + len);
    }
    d->count = n;
    return 0;
}

void FilePof0Apply(s32 *base, u8 *p, s32 size) {
    u8 *end;
    u8 b;
    u32 c;
    s32 off;
    s32 *ptr;
    s32 t;

    b = *p;
    c = b;
    off = 0;
    if (c == 0) {
        return;
    }
    end = p + size;

loop:
    if (p < end) {
        switch (c & 0xC0) {
        case 0x40:
            off += c & 0x3F;
            ptr = &base[off];
            if (*ptr != 0) {
                *ptr += (s32)base;
            }
            p += 1;
            break;
        case 0x80:
            t = ((c & 0x3F) << 8) + p[1];
            off += t;
            ptr = &base[off];
            if (*ptr != 0) {
                *ptr += (s32)base;
            }
            p += 2;
            break;
        case 0xC0:
            t = (((c & 0x3F) << 24) + p[3]) + ((p[2] << 8) + (p[1] << 16));
            off += t;
            ptr = &base[off];
            if (*ptr != 0) {
                *ptr += (s32)base;
            }
            p += 4;
            break;
        }
        c = *p;
        if (c != 0) {
            goto loop;
        }
    }
}
