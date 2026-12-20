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
extern u8 gCbufId[];
extern u8 D_800D6B60[];
void addPrimToList(u32 *arg0, struct SPRT *arg1);

/**
 * Places a 7x5 grid of 48-pixel SPRT sprites into the ST_PRIM_D primitive pool, links each one into
 * the current ordering table, then appends the buffer's 12-byte primitive from D_800D6B60. Runs every
 * frame while the map screen is displayed.
 */
void mapScreenDrawGrid(void) {
    register struct SPRT *sprt;
    register u32 *ot;
    register u32 row;
    register u32 col;

    sprt = (struct SPRT *)0x80199200;
    ot = (u32 *)((gCbufId[0] << 5) + (gCbufId - 0x23DC));
    row = 5;
    if (gCbufId[0] != 0) {
        sprt++;
    }
    do {
        row--;
        col = 7;
        do {
            col--;
            sprt->x = col * 48;
            sprt->y = row * 48;
            addPrimToList(ot, sprt);
            sprt += 2;
        } while (col != 0);
    } while (row != 0);
    addPrimToList(ot, (struct SPRT *)((gCbufId[0] * 0xC) + D_800D6B60));
}
