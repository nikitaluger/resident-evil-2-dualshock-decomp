/* identical to func_80075E98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void addPrimitive(void *, void *);
extern u8 gDrawBufferId[];
extern u8 fileScreenStep;
extern u8 D_800D5BF4[];
extern u8 D_800D6B60;

/**
 * Draws the page up/down arrows on the file screen into the current draw buffer. It fills two sprite
 * packets, using the highlighted texture column for the arrow matching the current file screen step,
 * positions them from the arrow position table and links them plus the screen's static arrow sprite
 * into the ordering table.
 */
void drawFilePageArrows(void) {
    s32 i;
    s32 xOfs;
    s8 uSelected;
    s8 uNormal;
    void *ot;
    void *sp;
    void *sprt;
    s32 vCoord;
    u8 *pArrowPos;

    sprt = (void *)0x8019C000;
    i = 2;
    ot = (gDrawBufferId[0] << 5) + (gDrawBufferId - 0x23E4);
    if (gDrawBufferId[0] != 0) {
        sprt = (void *)0x8019C014;
    }
    vCoord = 0x88;
    pArrowPos = D_800D5BF4;
    sp = (void *)((s8 *)sprt + 0xA);
    xOfs = 0x187;
    uNormal = 0x38;
    uSelected = 0x30;
    do {
        xOfs -= 0xBA;
        uNormal -= 0x10;
        i -= 1;
        uSelected -= 0x10;
        if (fileScreenStep == (i + 4)) {
            *(s8 *)((s8 *)sp + 2) = uSelected;
            *(s8 *)((s8 *)sp + 3) = vCoord;
        } else {
            *(s8 *)((s8 *)sp + 2) = uNormal;
            *(s8 *)((s8 *)sp + 3) = vCoord;
        }
        *(s16 *)((s8 *)sp - 2) = (s16) ((*(u16 *)pArrowPos + xOfs) - 0xA);
        *(s16 *)((s8 *)sp + 0) = (s16) (*(u16 *)(pArrowPos + 2) + 0x36);
        addPrimitive(ot, sprt);
        sprt += 0x28;
        sp = (void *)((s8 *)sp + 0x28);
    } while (i != 0);
    addPrimitive(ot, (void *)((gDrawBufferId[0] * 0xC) + (s32)&D_800D6B60));
}
