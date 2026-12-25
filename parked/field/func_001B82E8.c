/* Score 2740, 4 bytes short: the control flow and movz chains match; register allocation in the neighbour lookups differs. */
#include "common.h"

extern u16 D_00236CC0;
extern u16 *D_002378B4;
extern s8 D_00237408[];
extern s8 D_00237430[];
extern s8 D_00237458[];
extern s8 D_002378A0[];

void func_001B82E8(s32 x, s32 y, u16 kind) {
    s32 bank = ((D_00236CC0 & 0xF000) == 0xE000) ? (0x40) : (0);
    u16 *cell = &D_002378B4[(y * 40) + x];
    u32 here = cell[0];
    u16 right = cell[1];
    u16 up = cell[-40];
    u16 left = cell[-1];
    u16 down = cell[40];
    u16 tile;
    if (here > 0x20) {
        here = 0x21;
    }
    here = D_00237408[here];
    if (here == 0) {
        tile = kind;
    } else {
        if (up > 0x20) {
            up = 0x21;
        }
        if (right > 0x20) {
            right = 0x21;
        }
        if (down > 0x20) {
            down = 0x21;
        }
        if (left > 0x20) {
            left = 0x21;
        }
        up = D_00237408[up];
        down = D_00237408[down];
        tile = D_00237458[(kind * 33) + here];
        left = D_00237408[left];
        right = D_00237408[right];
        if (tile == 0xFFFF) {
            tile = kind;
        }
        if (here == 0x21) {
            tile = kind;
        }
        if (tile == 0x13) {
            u16 sides = up == 0x11;
            if (down == 0x11) {
                sides |= 2;
            }
            if (left == 0x12) {
                sides |= 4;
            }
            if (right == 0x12) {
                sides |= 8;
            }
            tile = D_002378A0[sides];
        }
        if (tile == 0x12) {
            if (up == 0x11) {
                tile = 0x10;
            }
            if (tile == 0x12) {
                if (down == 0x11) {
                    tile = 0xF;
                }
                if (tile == 0x12) {
                    if (left == 0x11) {
                        left = 0xE;
                    }
                    if (right == 0x11) {
                        right = 0xD;
                    }
                    if (left == 0x17) {
                        left = 0x10;
                    }
                    if (right == 0x16) {
                        right = 0x10;
                    }
                    if (right == 0x14) {
                        right = 0xF;
                    }
                    if (left == 0x15) {
                        left = 0xF;
                    }
                    if (left == 0xD) {
                        left = 0x13;
                    }
                    if (right == 0xE) {
                        right = 0x13;
                    }
                }
            }
        }
        if (tile == 0x11) {
            if (up == 0x12) {
                up = 0xF;
            }
            if (down == 0x12) {
                down = 0x10;
            }
            if (up == 0x17) {
                up = 0xD;
            }
            if (down == 0x15) {
                down = 0xD;
            }
            if (up == 0x16) {
                up = 0xE;
            }
            if (down == 0x14) {
                down = 0xE;
            }
            if (up == 0x10) {
                up = 0x13;
            }
            if (down == 0xF) {
                down = 0x13;
            }
            if (left == 0x12) {
                tile = 0xE;
            }
            if (tile == 0x11) {
                if (right == 0x12) {
                    tile = 0xD;
                }
            }
        }
        if (tile == 0xB) {
            if (up == 0x21) {
                tile = 0xF;
            }
        }
        if (tile == 0xC) {
            if (down == 0x21) {
                tile = 0x10;
            }
        }
        if (tile == 9) {
            if (left == 0x21) {
                tile = 0xE;
            }
        }
        if (tile == 0xA) {
            if (right == 0x21) {
                tile = 0xD;
            }
        }
        down = D_00237430[down];
        up = D_00237430[up];
        right = D_00237430[right];
        cell = &D_002378B4[(y * 40) + x];
        if (right == 0x21) {
            right = 0x60;
        }
        if (down == 0x21) {
            down = 0x60;
        }
        if (up == 0x21) {
            up = 0x60;
        }
        do {
            if (left == 0x21) {
                left = 0x60;
            }
        }
        while (0);
        left = D_00237430[left];
        cell[1] = right;
        cell[-40] = up;
        cell[40] = down;
        cell[-1] = left;
    }
    if (tile == 0x21) {
        tile = 0x60;
    } else
        if (tile == 0) {
        tile = 0x60;
    } else {
        tile = D_00237430[tile];
    }
    if ((D_00236CC0 & 0xF000) == 0xE000) {
        cell = &D_002378B4[(y * 40) + x];
        left = cell[-1];
        up = cell[-40];
        if ((tile != 0) && (tile != 0x60)) {
            up -= 0x40;
            left -= 0x40;
        }
        if (tile == 7) {
            if (up == 1) {
                tile = 0x11;
            }
        } else
            if (tile == 8) {
            if (up == 2) {
                tile = 0x13;
            }
        } else
            if (tile == 5) {
            if (left == 1) {
                tile = 0x10;
            }
        } else
            if (tile == 6) {
            if (left == 3) {
                tile = 0x14;
            }
        } else
            if (tile == 2) {
            if (left == 5) {
                D_002378B4[((y * 40) + x) - 1] = bank + 0x12;
            }
        } else
            if (tile == 3) {
            if (up == 7) {
                D_002378B4[((y * 40) + x) - 40] = bank + 0x15;
            }
        } else
            if (tile == 4) {
            if (up == 8) {
                D_002378B4[((y * 40) + x) - 40] = bank + 0x17;
            }
            if (left == 6) {
                D_002378B4[((y * 40) + x) - 1] = bank + 0x16;
            }
        }
        if ((tile != 0) && (tile != 0x60)) {
            tile += bank;
        }
    }
    D_002378B4[(y * 40) + x] = tile;
}
