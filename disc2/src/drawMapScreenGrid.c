/* identical to func_8007526C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SPRT {
    u8 tag[4];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x;
    s16 y;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
};
extern u8 gDrawBufferId[];
extern u8 D_800D6B18[];
void addPrimitive(u32 *arg0, struct SPRT *arg1);

/**
 * Lays out the map screen's 7x5 grid of 48x48 room tiles in the static sprite buffer for the current
 * draw buffer and links every tile into the ordering table, then links the extra per-buffer map
 * primitive.
 */
void drawMapScreenGrid(void) {
    register struct SPRT *pSprt;
    register u32 *pOt;
    register u32 row;
    register u32 col;

    pSprt = (struct SPRT *)0x80199200;
    pOt = (u32 *)((gDrawBufferId[0] << 5) + (gDrawBufferId - 0x23DC));
    row = 5;
    if (gDrawBufferId[0] != 0) {
        pSprt++;
    }
    do {
        row--;
        col = 7;
        do {
            col--;
            pSprt->x = col * 48;
            pSprt->y = row * 48;
            addPrimitive(pOt, pSprt);
            pSprt += 2;
        } while (col != 0);
    } while (row != 0);
    addPrimitive(pOt, (struct SPRT *)((gDrawBufferId[0] * 0xC) + D_800D6B18));
}
