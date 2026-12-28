#include "common.h"
#include "slots.h"

typedef struct Player00114E50 Player00114E50;

typedef struct {
    u8 pad0[0x14];
    void (*destroy)(Player00114E50 *);
    u8 pad18[4];
    void (*stop)(Player00114E50 *);
    s32 (*getStatus)(Player00114E50 *);
} PlayerFuncs00114E50;

struct Player00114E50 {
    PlayerFuncs00114E50 *funcs;
};

extern s32 D_00161894;
extern Player00114E50 *btlMoviePlayer;
extern void *D_0016CB9C;
extern void BattleFree(void *);

void func_00114ED8(void) {
    s32 status;

    if (D_00161894 != 0) {
        func_00256BB8();
        func_00256810();
        if (btlMoviePlayer != 0) {
            status = btlMoviePlayer->funcs->getStatus(btlMoviePlayer);
            if ((u32)(status - 3) < 2) {
                btlMoviePlayer->funcs->stop(btlMoviePlayer);
                btlMoviePlayer->funcs->destroy(btlMoviePlayer);
                BattleFree(D_0016CB9C);
                btlMoviePlayer = 0;
            }
        }
    }
}
