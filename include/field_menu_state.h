/*
 * Where the field menu's cursors are: six words for each kind of screen, in the
 * order of the top digit of gMenuPage (0x0000 items, 0x1000 skills, 0x2000
 * equipment, 0x3000 status, 0x4000 upgrades, 0x5000 set skills, 0x6000
 * tactics, 0x7000 options), then the memory card's.
 */
#ifndef FIELD_MENU_STATE_H
#define FIELD_MENU_STATE_H

#include "common.h"

typedef struct {
    struct {
        s32 page; /* which of the six kinds of item */
        s32 row;
        s32 who; /* who an item is used on */
        s32 pad[3];
    } item;
    struct {
        s32 member;
        s32 index;
        s32 other; /* who a skill is used on */
        s32 pad[3];
    } skill;
    struct {
        s32 who;
        s32 slot; /* which of the six things worn */
        s32 row;
        s32 command; /* 0 equip, 1 take off */
        s32 pad[2];
    } equip;
    struct {
        s32 member;
        s32 tab; /* 0 equipment, 1 set skills */
        s32 pad[4];
    } status;
    struct {
        s32 member;
        s32 slot;
        s32 set;
        s32 skill;
        s32 item;
        s32 part;
    } upgrade;
    struct {
        s32 member;
        s32 slot;
        s32 row;
        s32 index;
        s32 command; /* 0 put in, 1 take out */
        s32 pad;
    } setSkill;
    struct {
        s32 who; /* 0: everyone */
        s32 slot;
        s32 row;
        s32 pad0;
        s32 pad1;
        s32 pad2;
    } tactics;
    struct {
        s32 cursor;
        s32 value;
        s32 pad[4];
    } options;
    struct {
        s32 row;
        s32 answer;
        s32 port; /* memory card slot */
        s32 pad[3];
    } card;
} MenuState;

extern MenuState gMenuState;

#endif
