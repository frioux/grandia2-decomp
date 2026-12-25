#include "common.h"

extern char D_003FCA58[];
extern void func_002A6A80(char *);
extern char D_003FCA70[];
extern char D_003FCA88[];
extern char D_003FCAA0[];
extern char D_003FCAB8[];
extern char D_003FCAD0[];
extern char D_003FCAE8[];
extern char D_003FCB00[];
extern char D_003FCB18[];
extern char D_003FCB30[];
extern char D_003FCB48[];
extern char D_003FCB60[];
extern char D_003FCB70[];
extern char D_003FCB80[];

void njPtclDrawModel(void) {
    func_002A6A80(D_003FCA58);
}

void njPtclDrawMotion(void) {
    func_002A6A80(D_003FCA70);
}

void njPtclDrawObject(void) {
    func_002A6A80(D_003FCA88);
}

void njPtclDrawPolygon(void) {
    func_002A6A80(D_003FCAA0);
}

void njPtclDrawPolygon2(void) {
    func_002A6A80(D_003FCAB8);
}

void njPtclDrawShapeMotion(void) {
    func_002A6A80(D_003FCAD0);
}

void njPtclDrawSprite(void) {
    func_002A6A80(D_003FCAE8);
}

void njPtclPolygonEnd(void) {
    func_002A6A80(D_003FCB00);
}

void njPtclPolygonStart(void) {
    func_002A6A80(D_003FCB18);
}

void njPtclSpriteEnd(void) {
    func_002A6A80(D_003FCB30);
}

void njPtclSpriteStart(void) {
    func_002A6A80(D_003FCB48);
}

void njPtclStrip(void) {
    func_002A6A80(D_003FCB60);
}

void njPtclStripEnd(void) {
    func_002A6A80(D_003FCB70);
}

void njPtclStripStart(void) {
    func_002A6A80(D_003FCB80);
}
