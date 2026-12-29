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

extern s32 btlMovieReady;
extern Player00114E50 *btlMoviePlayer;
extern void *btlMovieParamsWork;
extern void BattleFree(void *);

void BtlMovieUpdate(void) {
    s32 status;

    if (btlMovieReady != 0) {
        func_00256BB8();
        movUpdate();
        if (btlMoviePlayer != 0) {
            status = btlMoviePlayer->funcs->getStatus(btlMoviePlayer);
            if ((u32)(status - 3) < 2) {
                btlMoviePlayer->funcs->stop(btlMoviePlayer);
                btlMoviePlayer->funcs->destroy(btlMoviePlayer);
                BattleFree(btlMovieParamsWork);
                btlMoviePlayer = 0;
            }
        }
    }
}
