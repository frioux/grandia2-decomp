#ifndef FIELD_MAP_H
#define FIELD_MAP_H

#include "common.h"

/* The map load: docs/map-loading.md. */

/* a file that may be compressed: the archives' entries often are */
#define PACKED_MAGIC 0x4332364C /* "L62C" */

typedef struct {
    u32 magic;
    u32 packedSize;
    u32 size;
    u8 data[1];
} PackedFile;

/* The first file of a map's archive: a header of counts and offsets from its
   start, one pair per subsystem. */
typedef struct {
    u8 pad00[4];
    s32 version;   /* 0x04 */
    s32 count08;
    s32 ofs0C;
    u8 pad10[8];
    s32 count18;
    s32 ofs1C;
    s32 count20;
    s32 ofs24;
    s32 count28;
    s32 ofs2C;
    s32 count30;
    s32 ofs34;
    s32 count38;
    s32 ofs3C;
    s32 count40;
    s32 ofs44;
    s32 count48;
    s32 ofs4C;
    s32 count50;
    s32 ofs54;
    u8 pad58[4];
    s32 ofs5C;
    s32 count60;
    s32 ofs64;
    s32 count68;
    s32 ofs6C;
    s32 count70;
    s32 ofs74;
    u8 pad78[4];
    s32 messages;  /* 0x7C: MsgSetMapData's block */
    s32 unk80;
    s32 ofs84;
    u8 pad88[4];
    s32 ofs8C;
    u8 pad90[4];
    s32 ofs94;
    s32 count98;
    s32 ofs9C;
    u8 padA0[4];
    s32 ofsA4;
    u8 padA8[4];
    s32 ofsAC;
    u8 padB0[8];
    s32 countB8;
    s32 ofsBC;
    u8 padC0[4];
    s32 ofsC4;
    s32 flagC8;
    s32 ofsCC;
    u8 padD0[8];
    s32 countD8;
    s32 ofsDC;
    s32 countE0;
    s32 ofsE4;
} MapHeader;

#endif
