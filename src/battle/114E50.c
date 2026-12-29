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

void BtlMovieExit(void) {
    if (btlMovieReady != 0) {
        if (btlMoviePlayer != 0) {
            btlMoviePlayer->funcs->stop(btlMoviePlayer);
            btlMoviePlayer->funcs->destroy(btlMoviePlayer);
            BattleFree(btlMovieParamsWork);
            btlMoviePlayer = 0;
        }
        movDestroy();
        btlMovieReady = 0;
    }
}
