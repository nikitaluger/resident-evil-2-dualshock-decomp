typedef struct {
    u8 pad0[0xD];
    u8 cursorSub;
    u8 padE[0x14];
    s8 listOfsX;
    s8 listOfsY;
    u8 pad24[6];
    u8 blinkTimer;
    u8 blinkDir;
    u8 pad2C[8];
    s16 listPosX;
    s16 listPosY;
} FileStatus;

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u16 w;
    u16 h;
    u8 u0;
    u8 v0;
    u16 clut;
} Sprt;

extern FileStatus g_statusScreenWork;
extern s16 itemListCursorOfs[][2];
extern u8 gDrawBufferId[];
extern u8 fileStatusDmode9[];
void addPrimitive(void *, void *);

/**
 * Draw the blinking selection cursor of the file screen's item list.
 * The cursor is two sprites taken from itemListCursorOfs for the item group
 * selected by `type`, offset by the highlighted entry's grid position, plus
 * one highlight primitive; the brightness pulses between 0 and 0x7C.
 */
void drawItemListCursor(u32 type) {
    Sprt *sp;
    u32 *ot;
    FileStatus *pSt;
    s32 x;
    s32 y;
    u32 i;
    u32 blink;
    u32 im;

    sp = (Sprt *) 0x8019BD00;
    i = 2;
    ot = (u32 *) ((gDrawBufferId[0] << 5) + (gDrawBufferId - 0x23F0));
    pSt = &g_statusScreenWork;
    x = pSt->listPosX + pSt->listOfsX;
    y = pSt->listPosY + pSt->listOfsY;
    type *= 3;
    if (pSt->blinkDir != 0) {
        if (pSt->blinkTimer < 0x46) {
            pSt->blinkDir = 0;
        }
        blink = pSt->blinkTimer - 3;
    } else {
        if (pSt->blinkTimer > 0x7C) {
            pSt->blinkDir = 1;
        }
        blink = pSt->blinkTimer + 3;
    }
    { extern u8 fileStatusBlinkTimer; fileStatusBlinkTimer = blink; }
    im = pSt->cursorSub;
    if (im == 10) {
        x += 0x28;
        y -= 0x26;
    } else {
        x += (im & 1) * 0x28;
        y += (im >> 1) * 0x1E;
    }
    if (gDrawBufferId[0] != 0) {
        sp++;
    }
    do {
        i--;
        sp->x0 = itemListCursorOfs[i + type][0] + x;
        sp->y0 = itemListCursorOfs[i + type][1] + y;
        sp->r0 = pSt->blinkTimer;
        sp->g0 = pSt->blinkTimer;
        sp->b0 = pSt->blinkTimer;
        addPrimitive(ot, sp);
        sp += 2;
    } while (i != 0);
    addPrimitive(ot, (void *) ((gDrawBufferId[0] * 0xC) + fileStatusDmode9));
}
