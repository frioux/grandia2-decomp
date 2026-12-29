#include "common.h"

extern s32 njCnkBlendMode;
extern s32 njCnkMotion;
extern f32 njCnkMotionFrame;
extern s32 njCnkMotionNode;

void njSetCnkBlendMode(s32 value) {
    njCnkBlendMode = value;
}

void njCnkStartMotion(s32 arg0, f32 fparg0) {
    njCnkMotion = arg0;
    njCnkMotionFrame = fparg0;
    njCnkMotionNode = 0;
}

void njSetCnkMotion(s32 arg0, f32 fparg0) {
    njCnkMotion = arg0;
    njCnkMotionFrame = fparg0;
    njCnkMotionNode = 0;
}

void njCnkNextMotionNode(void) {
    njCnkMotionNode += 1;
}
