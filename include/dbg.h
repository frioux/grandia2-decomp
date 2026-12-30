/* The debug user interface: windows over a text grid, widgets and menus in
 * them, and a mouse pointer. */
#ifndef DBG_H
#define DBG_H

typedef struct DbgQuad { /* one quadword of a GS packet */
    u64 lo, hi;
} DbgQuad;

/* A window. Position and size are in character cells. The windows are a list
 * through next and prev (indices into dbgWindows), in order of layer. */
typedef struct DbgWindow {
    s32 next;
    s32 prev;
    s32 layer;
    s32 flags; /* 1 hidden, 2 takes the pointer, 4 open, 8 folded, 0x10 has a title bar */
    s32 x, y, w, h;
    char *title;
} DbgWindow;

typedef struct DbgWidget {
    s32 type; /* 0 button, 1 menu button, 2 toggle, 3 text box, 4 label, 5 slider, 6 list */
    DbgWindow *window;
    s32 x, y;
    u32 w, h;
    char *text;                   /* a list's items */
    struct DbgWidget *scroll;     /* a list's slider */
    s32 flags;                    /* 0x80 held down */
    s32 line;                     /* a list's chosen line */
    s32 enabled;
    void (*action)(struct DbgWidget *);
    void *target; /* a menu button's menu, a slider's list, a label's string pointer */
    s32 min, max; /* a text box's scroll and length, a list's rows and count */
    s32 value;    /* a text box's cursor, a list's first row */
} DbgWidget;

typedef struct DbgMenu {
    char *title;
    u8 **labels;
    s32 *items; /* a flag word per entry; the first word also holds the menu's state */
    s32 count;
    DbgWindow *window; /* the window it belongs to */
    DbgWindow *box;    /* the window it is drawn in */
    s32 dx, dy;
    u32 width;
    s32 height;
    u32 top;
    u32 type;
    struct DbgMenu **submenus;
    void (*chosen)(struct DbgMenu *);
    s16 unk38;
    s16 unk3A;
    s32 timer;
    s32 selected;
    s32 buttons; /* the pointer buttons that opened it */
} DbgMenu;

/* The pointer, in pixels. */
typedef struct DbgPointer {
    s16 x, y;
    u16 held;
    u16 unk6;
    u16 pressed;
    u16 previous;
    u16 moved;
} DbgPointer;

extern DbgWindow dbgWindows[];
extern DbgWidget dbgWidgets[];
extern DbgMenu dbgMenus[];
extern DbgPointer dbgPointer;
extern s32 dbgCellHeight;
extern s32 dbgCellWidth;
extern s32 dbgCursorCbp;
extern u8 dbgCursorClut[];
extern u8 dbgCursorImage[];
extern s32 dbgCursorPacket;
extern s32 dbgCursorTbp;
extern DbgWindow *dbgDragWindow;
extern s32 dbgDragX;
extern s32 dbgDragY;
extern s32 dbgDrawIndex;
extern s32 dbgDrawNext;
extern u8 dbgFoldMark[];
extern s32 dbgFontCbp;
extern u8 dbgFontClut[];
extern u8 dbgFontImage[];
extern s32 dbgFontTbp;
extern s32 dbgHoldCount;
extern u8 dbgKey;
extern s32 dbgMenuTracking;
extern s32 dbgMouseButtons;
extern s32 dbgMouseButtonsDown;
extern s32 dbgMouseButtonsPrev;
extern s32 dbgPacket;
extern s32 dbgPointerMaxX;
extern s32 dbgPointerMaxY;
extern u16 dbgPointerPressed[];
extern s16 dbgPointerY[];
extern s32 dbgScreenHeight;
extern s32 dbgScreenWidth;
extern char dbgTextCursorMark[];
extern s32 dbgWindowCount;
extern s32 dbgWindowLayers[];

/* seven or eight arguments */
DbgWidget *dbgWidgetCreate();
void dbgWidgetMeasure(u32 *w, u32 *h, DbgWidget *widget);
void dbgMenuAttach(s32, s32, s32, s32, s32, DbgMenu *, s32);
s32 dbgMenuAlloc(char *title, u8 **labels, s32 *items, s32 count, s32 width, s32 height, s32 type,
                 void (*chosen)(DbgMenu *));
u64 *dbgBoxSetup(u64 *p);
DbgWidget *dbgButtonCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
u64 *dbgCursorDraw(u64 *p, s32 x, s32 y);
void dbgCursorLoad(void);
DbgQuad *dbgCursorPacketEnd(DbgQuad *p);
void dbgCursorPut(s32 a, s32 b);
u64 *dbgDrawBox(u64 *packet, s32 x, s32 y, s32 w, s32 h, u8 r, u8 g, u8 b);
void dbgFontInit(s32 a, s32 b);
void dbgFontLoad(void);
u32 *dbgFontPutChar(u32 *packet, s32 x, s32 y, s32 width, s32 height, u8 ch);
u64 *dbgFontSetup(u64 *p, s64 alpha);
void dbgLabelCreate(s32 a, s32 b, s32 c, s32 d);
DbgWidget *dbgListBoxCreate(s32 x, s32 y, s32 width, s32 height, u32 min, s32 value, u32 max, s32 attr);
void dbgListBoxScroll(DbgWidget *slider);
void dbgMenuAttachPopup(s32 a, DbgMenu *s, s32 flags);
DbgWidget *dbgMenuButtonCreate(s32 a, s32 b, s32 c, s32 d, s32 e, DbgMenu *s);
s32 dbgMenuCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void dbgMenuDraw(DbgMenu *m);
s32 dbgMenuIsOpen(void);
void dbgMenuLayout(s32 *x, s32 b, s32 *y, DbgMenu *m);
void dbgMenuMeasure(u32 *w, u32 *h, u32 *top, DbgMenu *m);
void dbgMenuOpen(DbgMenu *menu);
void dbgMenuTrack(DbgMenu *m);
void dbgMenusDraw(s32 owner);
void dbgMenusInit(void);
void dbgMenusPopup(s32 x, s32 y, DbgWindow *parent);
void dbgMenusTrack(s32 a, s32 b, s32 owner);
void dbgMenusUpdate(void);
DbgQuad *dbgPacketBegin(DbgQuad *p);
DbgQuad *dbgPacketEnd(DbgQuad *p);
s32 dbgPointInRect(s32 x, s32 y, u32 w, u32 h, s32 px, s32 py);
void dbgPointerInit(s32 a, s32 b, s32 c, s32 d);
void dbgPointerRead(void);
s32 dbgPointerUpdate(u8 *p);
void dbgPrint(u8 *s, s32 x, s32 y, s32 attr);
void dbgPrintToPacket(s32 p, u8 *s, s32 x, s32 y, s32 attr);
DbgWidget *dbgSliderCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
void dbgSliderDrag(DbgWidget *s);
void dbgSliderPress(DbgWidget *w);
s32 dbgSubMenuCreate(s32 a, s32 b, s32 c, s32 d);
DbgWidget *dbgTextBoxCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, char *g, s32 h, s32 i);
u8 dbgTextBoxKey(DbgWidget *w, u8 c);
DbgWidget *dbgToggleCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 on, s32 g);
void dbgUiInit(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 dbgUiUpdate(s32 arg0, s8 arg1);
void dbgWidgetDelete(void *arg0);
void dbgWidgetDisable(DbgWidget *w);
void dbgWidgetDraw(DbgWidget *w);
void dbgWidgetEnable(DbgWidget *w);
void dbgWidgetPress(DbgWidget *w);
void dbgWidgetRelease(DbgWidget *w);
s32 dbgWidgetsBusy(void);
void dbgWidgetsDraw(DbgWindow *window);
void dbgWidgetsInit(void);
s32 dbgWidgetsKey(u8 key, DbgWindow *window);
s32 dbgWidgetsPointer(s32 px, s32 py, DbgWindow *window);
void dbgWidgetsRedraw(DbgWindow *window);
void dbgWidgetsUpdate(void);
void dbgWindowClose(DbgWindow *window);
void dbgWindowDrag(DbgWindow *win, s32 x, s32 y);
void dbgWindowDraw(DbgWindow *e);
DbgWindow *dbgWindowGetRoot(void);
void dbgWindowHide(DbgWindow *w);
DbgWindow *dbgWindowOpen(s32 x, s32 y, s32 w, s32 h, s32 z, char *title);
void dbgWindowPrint(DbgWindow *w, s32 x, s32 y, char *s, s32 attr);
void dbgWindowRaise(DbgWindow *o);
void dbgWindowSetLayer(DbgWindow *w, s32 priority);
void dbgWindowShow(DbgWindow *w);
void dbgWindowTitleClick(s32 index, s32 arg, DbgWindow *w);
void dbgWindowsDraw(void);
void dbgWindowsInit(void);
void dbgWindowsInput(void);

#endif
