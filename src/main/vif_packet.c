/* The VIF packet the frame is built in, and sending it. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    u32 w[4];
} Qword;

typedef unsigned int u128_ __attribute__((mode(TI)));

typedef union {
    u128_ all;
    u32 word[4];
} DmaTag;

extern volatile s32 gsVblankCount;
extern s32 vifSendingIndex;
extern s32 vifLastSentIndex;
extern s32 vifDmaTimerCount;
extern volatile s32 vifBufferState[];
extern u32 vifUnpackAddr; /* the VU memory address it writes to */
extern u32 *gsPacketPtr;
extern u32 *vifDirectCodePtr;
extern s32 vifDirectCount;
extern u32 *vifUnpackCodePtr;
extern u32 vifUnpackCount;
extern u32 *vifDmaTagPtr;
extern void FlushCache(s32);
extern u32 vifUnpackTotalBytes;
extern char D_003FD610[];
extern s32 printf(const char *, ...);
extern volatile s32 vifBuildIndex;
extern volatile u8 vifPacketData[][0x200000];
extern void DisableIntc(s32);
extern void EnableIntc(s32);
extern u32 *vifRecordEndPtr;
extern u32 *vifRecordStart;
extern char D_003FD628[];
extern DmaTag *vifPacketEndTag;
extern s32 vifReadyIndex;
extern s32 vifPacketWords;
extern char D_003FD658[];
extern void InvalidDCache(void *, void *);
extern s32 dmaSync(s32, s32);
extern void dmaSend(s32, void *);
extern u8 vifPacketBufferEnd[];
extern u8 vifInitChain[];
extern void dmaOpenChannel(s32);
extern void AddDmacHandler();
extern void EnableDmac(s32);

s32 vifPacketBegin(void);
void vifAddCntTag(void);
void vifCloseDmaTag(void);
s32 vifPacketEnd(void);
s32 vifPacketSend(void);

s32 vblankCount(void) {
    return gsVblankCount;
}

/* Interrupts off, retried until the CPU's status register agrees. */
static __inline__ void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

s32 vifDmaHandler(void) {
    s32 slot;

    disable();
    slot = vifSendingIndex;
    if (slot != -1) {
        vifDmaTimerCount = *(volatile s32 *)0x10000800;
        vifBufferState[slot] = 4;
        vifLastSentIndex = slot;
        vifSendingIndex = -1;
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}

void vifAddMscnt(void) {
    *gsPacketPtr++ = 0x17000000;
    vifUnpackAddr = 0;
}

void vifAddMscal(void) {
    *gsPacketPtr++ = 0x14000000;
    vifUnpackAddr = 0;
}

void vifAddFlusha(void) {
    *gsPacketPtr++ = 0x13000000;
}

void vifAlignQword(void) {
    while ((u32)gsPacketPtr & 0xF) {
        *gsPacketPtr++ = 0;
    }
}

void vifUnpackWord(u32 value) {
    *gsPacketPtr++ = vifUnpackAddr | 0x60018000;
    *gsPacketPtr++ = value;
    vifUnpackAddr++;
}

void vifRunZero(void) {
    vifUnpackWord(0);
    vifAddFlusha();
    vifAddMscnt();
}

void vifDirectBegin(void) {
    if (!((u32)gsPacketPtr & 0xF)) {
        *gsPacketPtr++ = 0;
    }
    vifAlignQword();
    vifDirectCodePtr = gsPacketPtr - 1;
    vifDirectCount = 0;
    gsPacketPtr += 0; /* forces the registers of the two stores above */
}

/* hand-written: append quadwords to the packet at gsPacketPtr */
void vifDirectAddQwords(void *src, s32 count) {
    asm volatile(
        ".set noreorder\n"
        "lui $7, 0x82\n"
        "lui $3, %%hi(gsPacketPtr)\n"
        "lw $2, 0xBA4($7)\n"
        "addiu $3, $3, %%lo(gsPacketPtr)\n"
        "addu $2, $2, $5\n"
        "sw $2, 0xBA4($7)\n"
        "lw $2, 0x0($3)\n"
        "1:\n"
        "lw $6, 0x0($4)\n"
        "sw $6, 0x0($2)\n"
        "lw $10, 0x4($4)\n"
        "sw $10, 0x4($2)\n"
        "lw $11, 0x8($4)\n"
        "sw $11, 0x8($2)\n"
        "lw $12, 0xC($4)\n"
        "sw $12, 0xC($2)\n"
        "addi $5, $5, -1\n"
        "addiu $4, $4, 0x10\n"
        "addiu $2, $2, 0x10\n"
        "bgtz $5, 1b\n"
        "nop\n"
        "sw $2, 0x0($3)\n"
        ".set reorder\n"
        : : );
}

void vifDirectSetCount(s32 arg0) {
    vifDirectCount = arg0;
}

void vifUnpackBegin(void) {
    vifUnpackCodePtr = gsPacketPtr;
    vifUnpackCount = 0;
    gsPacketPtr++;
}

/* hand-written: append quadwords to the packet at gsPacketPtr */
void vifUnpackAddQwords(void *src, s32 count) {
    asm volatile(
        ".set noreorder\n"
        "lui $7, 0x82\n"
        "lui $3, %%hi(gsPacketPtr)\n"
        "lw $2, 0xB94($7)\n"
        "addiu $3, $3, %%lo(gsPacketPtr)\n"
        "addu $2, $2, $5\n"
        "sw $2, 0xB94($7)\n"
        "lw $2, 0x0($3)\n"
        "1:\n"
        "lw $6, 0x0($4)\n"
        "sw $6, 0x0($2)\n"
        "lw $10, 0x4($4)\n"
        "sw $10, 0x4($2)\n"
        "lw $11, 0x8($4)\n"
        "sw $11, 0x8($2)\n"
        "lw $12, 0xC($4)\n"
        "sw $12, 0xC($2)\n"
        "addi $5, $5, -1\n"
        "addiu $4, $4, 0x10\n"
        "addiu $2, $2, 0x10\n"
        "bgtz $5, 1b\n"
        "nop\n"
        "sw $2, 0x0($3)\n"
        ".set reorder\n"
        : : );
}

void vifUnpackAddWords(u32 *src, s32 n) {
    s32 i;

    vifUnpackCount += n;
    for (i = 0; i < n; i++) {
        *gsPacketPtr++ = *src++;
    }
}

void vifUnpackAddVec3(u32 *src, s32 n) {
    s32 i;
    s32 j;

    vifUnpackCount += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 3; j++) {
            *gsPacketPtr++ = *src++;
        }
    }
}

void vifUnpackAddVec2(u32 *src, s32 n) {
    s32 i;
    s32 j;

    vifUnpackCount += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            *gsPacketPtr++ = *src++;
        }
    }
}

void vifSplitDmaTag(void) {
    Qword *p;
    Qword *start;

    vifAlignQword();
    start = (void *)vifDmaTagPtr;
    p = (Qword *) gsPacketPtr;
    start->w[0] = ((((u8 *) p - (u8 *) start) >> 4) - 1) | 0x10000000;
    vifDmaTagPtr = (u32 *)p;
    p->q = 0;
    start = p + 1;
    p->w[0] = 0x10000000;
    gsPacketPtr = (u32 *) start;
}

void vifPacketFlush(void) {
    if (vifUnpackTotalBytes != 0) {
        vifCloseDmaTag();
        vifPacketEnd();
        FlushCache(0);
        vifPacketSend();
        vifPacketBegin();
        vifAddCntTag();
    }
}

s32 vifGetRemainingQwc(void) {
    return 0x20000 - ((u32) vifUnpackTotalBytes >> 4);
}

void vifDirectEnd(void) {
    *vifDirectCodePtr = vifDirectCount | 0x51000000;
}

/* close the open VIF UNPACK: fill in its code now that its length is known */
void vifUnpackEnd(u32 format) {
    vifUnpackTotalBytes += (u8 *)gsPacketPtr - (u8 *)vifUnpackCodePtr;
    *vifUnpackCodePtr = vifUnpackAddr | (((format | 0x60) << 24) | ((vifUnpackCount << 16) | 0x8000));
    vifUnpackAddr += vifUnpackCount;
    if (vifUnpackAddr >= 0x100) {
        printf(D_003FD610);
        for (;;) {
        }
    }
    if (gsPacketPtr - vifDmaTagPtr > 0x32000) {
        vifSplitDmaTag();
    }
}

/* Wait for a free buffer and begin a packet in it, or go on with the open one. */
s32 vifPacketBegin(void) {
again:
    if (vifBufferState[vifBuildIndex] == 0 || vifBufferState[vifBuildIndex] == 4) {
        DisableIntc(2);
        vifBufferState[vifBuildIndex] = 1;
        gsPacketPtr = vifDmaTagPtr = (u32 *) vifPacketData[vifBuildIndex];
        EnableIntc(2);
    } else if (vifBufferState[vifBuildIndex] == 1) {
        gsPacketPtr = vifDmaTagPtr;
    } else {
        goto again;
    }
    vifUnpackTotalBytes = 0;
    return vifBuildIndex;
}

void vifRecordBegin(void) {
    vifRecordStart = vifRecordEndPtr = gsPacketPtr;
}

void vifAddRefTag(u32 a, u32 b) {
    u32 *p = gsPacketPtr;

    ((Qword *)p)->q = 0;
    ((Qword *)p)->w[0] = b | 0x30000000;
    ((Qword *)p)->w[1] = a;
    p += 4;
    gsPacketPtr = p;
    vifDmaTagPtr = (u32 *)p;
}

void vifAddCntTag(void) {
    u32 *p = gsPacketPtr;

    ((Qword *)p)->q = 0;
    ((Qword *)p)->w[0] = 0x10000000;
    p += 4;
    vifUnpackAddr = 0;
    gsPacketPtr = p;
}

s32 vifResetUnpackAddr(void) {
    s32 ret;

    vifUnpackAddr = 0;
    return ret;
}

void vifCloseDmaTag(void) {
    u8 *end;
    u32 *tag;
    s32 n;

    vifAlignQword();
    tag = (void *)vifDmaTagPtr;
    end = (u8 *)gsPacketPtr;
    n = (s32)(end - (u8 *)vifPacketData - vifBuildIndex * 0x200000) >> 2;
    *tag |= ((end - (u8 *)tag) >> 4) - 1;
    if (n > 0x80000) {
        printf(D_003FD628, end);
        for (;;) {
        }
    }
    vifDmaTagPtr = (u32 *)gsPacketPtr;
}

void vifRecordEnd(void) {
    vifAlignQword();
    vifRecordEndPtr = gsPacketPtr;
}

void vifWaitPacketSent(void) {
    s32 i;

    while (vifBufferState[vifBuildIndex ^ 1] == 2) {
        for (i = 0; i < 100 && vifBufferState[vifBuildIndex ^ 1] == 2; i++) {
        }
    }
}

s32 vifPacketEnd(void) {
    DmaTag *tag = (void *)vifDmaTagPtr;
    s32 used;

    tag->all = 0;
    tag->word[0] = 0x70000000;
    vifBufferState[vifBuildIndex] = 2;
    used = (u8 *) tag - (u8 *) vifPacketData;
    vifReadyIndex = vifBuildIndex;
    vifPacketEndTag = tag;
    if ((used - (vifBuildIndex << 21)) >> 2 > 0x80000) {
        printf(D_003FD658);
    }
    vifPacketWords = (used - (vifBuildIndex << 21)) >> 2;
    vifBuildIndex ^= 1;
    return used - (vifBuildIndex << 21);
}

s32 vifRecordGetSize(void) {
    return (s32)vifRecordEndPtr - (s32)vifRecordStart;
}

s32 vifPacketSend(void) {
    s32 n;

    if (vifReadyIndex == -1 && vifLastSentIndex == vifReadyIndex) {
        return;
    }
    n = vifReadyIndex == -1 ? vifLastSentIndex : vifReadyIndex;
    if (vifBufferState[n] != 2 && vifBufferState[n] != 4) {
        return;
    }
    while (vifSendingIndex != -1) {
        dmaSync(1, 1);
    }
    DisableIntc(2);
    vifSendingIndex = n;
    vifBufferState[n] = 3;
    if (vifReadyIndex != -1) {
        vifReadyIndex = -1;
    } else {
        vifLastSentIndex = vifReadyIndex;
    }
    *(volatile s32 *)0x10000800 = 0;
    InvalidDCache((void *)vifPacketData[vifSendingIndex], vifPacketBufferEnd);
    dmaSend(1, (void *)vifPacketData[vifSendingIndex]);
    EnableIntc(2);
    return vifSendingIndex;
}

void vifPacketDiscard(void) {
    if ((vifReadyIndex != (-1)) && (vifBufferState[vifReadyIndex] == 2)) {
        vifBufferState[vifReadyIndex] = 3;
        vifSendingIndex = -1;
        vifBufferState[vifReadyIndex] = 4;
        do { vifReadyIndex = -1; } while (0); /* a plain store gets the registers the other way round */
    }
}

void vifInit(void) {
    dmaOpenChannel(1);
    dmaSync(1, 1);
    dmaSend(1, vifInitChain);
    dmaSync(1, 1);
    vifBufferState[1] = 0;
    vifBufferState[0] = vifBufferState[1];
    vifReadyIndex = -1;
    vifSendingIndex = -1;
    vifLastSentIndex = -1;
    vifBuildIndex = 0;
    AddDmacHandler(1, vifDmaHandler, 0);
    EnableDmac(1);
}
