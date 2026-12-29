#include "common.h"

extern u16 gMsgState;
extern u16 *evtMsgTileGrid;
extern s8 gEvtMsgTileKindTable[];
extern s8 evtMsgTilePieceTable[];
extern s8 evtMsgTileMergeTable[];
extern s8 evtMsgTileJunctionTable[];

void EvtMsgTilePut(s32 x, s32 y, u16 kind);

void EvtMsgTileLine(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    s32 var_s0_2;
    if (arg0 == arg2) {
        var_s0 = arg1;
        if (arg3 >= var_s0) {
            do {
                var_a1 = var_s0;
                var_s0 += 1;
                EvtMsgTilePut(arg0, var_a1, 0x11);
            }
            while (arg3 >= var_s0);
            var_a1 = var_s0;
        }
    } else {
        var_s0_2 = arg0;
        if (arg2 >= var_s0_2) {
            var_a0 = var_s0_2;
            do {
                var_s0_2 += 1;
                EvtMsgTilePut(var_a0, arg1, 0x12);
                var_a0 = var_s0_2;
            }
            while (arg2 >= var_s0_2);
        }
    }
}

/* Writes one cell of the 40 wide tile map and reshapes it and its four
   neighbours to join up. */
void EvtMsgTilePut(s32 x, s32 y, u16 kind) {
    u16 c, s0, up, down, left, right, m;
    u16 w;
    s32 hi;

    hi = ((gMsgState & 0xF000) == 0xE000) ? 0x40 : 0;
    c = evtMsgTileGrid[y * 40 + x];
    if (c >= 0x21) c = 0x21;
    c = gEvtMsgTileKindTable[c];
    if (c == 0) {
        s0 = kind;
    } else {
        up = evtMsgTileGrid[y * 40 + x - 40];
        down = evtMsgTileGrid[y * 40 + x + 40];
        left = evtMsgTileGrid[y * 40 + x - 1];
        right = evtMsgTileGrid[y * 40 + x + 1];
        s0 = evtMsgTileMergeTable[c + kind * 33];
        if (up >= 0x21) up = 0x21;
        if (down >= 0x21) down = 0x21;
        if (left >= 0x21) left = 0x21;
        if (right >= 0x21) right = 0x21;
        up = gEvtMsgTileKindTable[up];
        down = gEvtMsgTileKindTable[down];
        left = gEvtMsgTileKindTable[left];
        if (s0 == 0xFFFF) s0 = kind;
        if (c == 0x21) s0 = kind;
        right = gEvtMsgTileKindTable[right];
        if (s0 == 0x13) {
            m = up == 0x11;
            if (down == 0x11) m |= 2;
            if (left == 0x12) m |= 4;
            if (right == 0x12) m |= 8;
            s0 = evtMsgTileJunctionTable[m];
        }
        if (s0 == 0x12) {
            if (up == 0x11) s0 = 0x10;
            if (s0 == 0x12) {
                if (down == 0x11) s0 = 0xF;
                if (s0 == 0x12) {
                    if (left == 0x11) left = 0xE;
                    if (left == 0x17) left = 0x10;
                    if (left == 0x15) left = 0xF;
                    if (left == 0xD) left = 0x13;
                    if (right == 0x11) right = 0xD;
                    if (right == 0x16) right = 0x10;
                    if (right == 0x14) right = 0xF;
                    if (right == 0xE) right = 0x13;
                }
            }
        }
        if (s0 == 0x11) {
            if (up == 0x12) up = 0xF;
            if (up == 0x17) up = 0xD;
            if (up == 0x16) up = 0xE;
            if (up == 0x10) up = 0x13;
            if (down == 0x12) down = 0x10;
            if (down == 0x15) down = 0xD;
            if (down == 0x14) down = 0xE;
            if (down == 0xF) down = 0x13;
            if (left == 0x12) s0 = 0xE;
            if (s0 == 0x11) {
                if (right == 0x12) s0 = 0xD;
            }
        }
        if (s0 == 0xB) {
            if (up == 0x21) s0 = 0xF;
        }
        if (s0 == 0xC) {
            if (down == 0x21) s0 = 0x10;
        }
        if (s0 == 9) {
            if (left == 0x21) s0 = 0xE;
        }
        if (s0 == 0xA) {
            if (right == 0x21) s0 = 0xD;
        }
        up = evtMsgTilePieceTable[up];
        down = evtMsgTilePieceTable[down];
        left = evtMsgTilePieceTable[left];
        right = evtMsgTilePieceTable[right];
        if (up == 0x21) up = 0x60;
        if (down == 0x21) down = 0x60;
        if (left == 0x21) left = 0x60;
        if (right == 0x21) right = 0x60;
        evtMsgTileGrid[y * 40 + x - 40] = up;
        evtMsgTileGrid[y * 40 + x + 40] = down;
        evtMsgTileGrid[y * 40 + x - 1] = left;
        evtMsgTileGrid[y * 40 + x + 1] = right;
    }
    if (s0 == 0x21) {
        s0 = 0x60;
    } else if (s0 == 0) {
        s0 = 0x60;
    } else {
        s0 = evtMsgTilePieceTable[s0];
    }
    w = gMsgState & 0xF000;
    if (w == 0xE000) {
        up = evtMsgTileGrid[y * 40 + x - 40];
        left = evtMsgTileGrid[y * 40 + x - 1];
        if ((gMsgState & 0xF000) == w && s0 != 0 && s0 != 0x60) {
            up -= 0x40;
            left -= 0x40;
        }
        if (s0 == 7) {
            if (up == 1) s0 = 0x11;
        } else if (s0 == 8) {
            if (up == 2) s0 = 0x13;
        } else if (s0 == 5) {
            if (left == 1) s0 = 0x10;
        } else if (s0 == 6) {
            if (left == 3) s0 = 0x14;
        } else if (s0 == 2) {
            if (left == 5) evtMsgTileGrid[y * 40 + x - 1] = hi + 0x12;
        } else if (s0 == 3) {
            if (up == 7) evtMsgTileGrid[y * 40 + x - 40] = hi + 0x15;
        } else if (s0 == 4) {
            if (up == 8) evtMsgTileGrid[y * 40 + x - 40] = hi + 0x17;
            if (left == 6) evtMsgTileGrid[y * 40 + x - 1] = hi + 0x16;
        }
        if (s0 != 0 && s0 != 0x60) s0 += hi;
    }
    evtMsgTileGrid[y * 40 + x] = s0;
}
