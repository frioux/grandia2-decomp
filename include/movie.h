#ifndef MOVIE_H
#define MOVIE_H

#include "common.h"
#include "sce_mc.h" /* SemaParam */

/* The movie player's input ring: the stream is read into it and fed to the
   picture decoder by DMA. */

/* where a time stamp applies in the ring */
typedef struct {
    s64 pts; /* -1: none */
    s64 dts;
    s32 pos; /* offset in the ring */
    s32 len;
} MovTimeStamp; /* size 0x18 */

typedef struct {
    u64 tag;
    u64 pad;
} MovDmaTag; /* size 0x10 */

typedef struct {
    u8 *data;
    MovDmaTag *tag; /* one per 2048 byte piece of data, and one to close the ring */
    s32 n;          /* pieces */
    s32 dmaStart;
    s32 dmaN;
    s32 readBytes;
    s32 buffSize;
    u32 env[9];     /* DMA and decoder registers, saved while stopped */
    s32 sema;
    s32 isActive;
    s64 totalBytes;
    MovTimeStamp *ts;
    s32 nTs;
    s32 countTs;
    s32 wtTs;
} ViBuf; /* size 0x60 */


/* the picture decoder: Sony's sceMpeg and the ring that feeds it */
typedef struct {
    u8 mpeg[0x48]; /* sceMpeg */
    ViBuf viBuf;
    s32 state;
} VideoDec;

/* the ring of decoded pictures, waiting to be shown */
typedef struct {
    u8 *base;            /* the pictures, 0x8C000 apart */
    s32 *tag[2];         /* each one's display packet */
    volatile s32 write;
    volatile s32 count;
    s32 size;
} VoBuf;

#endif
