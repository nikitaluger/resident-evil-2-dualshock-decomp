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
extern s16 D_800D5C34;
extern s16 D_800D5C36;
extern u16 gStatusGaugePosTable[][2];
extern u16 D_800AB08A[][2];
extern u8 D_800D6A10[];
extern u8 D_800D6B00[];
s32 getClut(s32 arg0, s32 arg1);
void addPrimToList(u32 *arg0, struct SPRT *arg1);

/**
 * Queues the status-screen gauge sprites: the eight segments take their
 * positions from the gauge position tables plus the status screen origin, the
 * active segment is coloured from the status state (red once its mode is 3 or
 * more), and the prebuilt prim blocks for the current double buffer are linked
 * into the ordering table.
 */
void drawStatusGaugePrims(void) {
    register struct SPRT *spr;
    register u32 i;
    s32 ofsX;
    s32 ofsY;
    u32 *ot;
    register u8 *temp_v0p;
    u8 *pStatus;

    spr = (struct SPRT *)0x8019B800;
    i = 8;
    ofsX = D_800D5C34;
    ofsY = D_800D5C36;
    ot = (u32 *)(((&gCbufId[0]) - 0x23F0) + (gCbufId[0] << 5));
    if (gCbufId[0] != 0) {
        spr++;
    }
    /* the four upper segments */
    do {
        i -= 1;
        spr->x = (s16)(gStatusGaugePosTable[i][0] + ofsX);
        spr->y = (s16)(D_800AB08A[i][0] + ofsY);
        addPrimToList(ot, spr);
        spr += 2;
    } while (i >= 5U);
    addPrimToList(ot, (struct SPRT *)((gCbufId[0] * 0xC) + D_800D6A10));
    pStatus = D_800D6A10 - 0xE10;
    /* the four lower segments, one of them highlighted */
    do {
        i -= 1;
        if (pStatus[0] != 0) {
            spr->r0 = 0x28;
            spr->g0 = 0x28;
            spr->b0 = 0x28;
        } else {
            if (pStatus[-2] == i) {
                if (pStatus[-0xF] >= 3U) {
                    spr->r0 = 0x80;
                    spr->g0 = 0x40;
                    spr->b0 = 0x40;
                } else {
                    spr->r0 = 0x80;
                    spr->g0 = 0x80;
                    spr->b0 = 0x80;
                }
            } else {
                spr->r0 = 0x28;
                spr->g0 = 0x28;
                spr->b0 = 0x28;
            }
        }
        spr->x = (s16)(gStatusGaugePosTable[i][0] + ofsX);
        spr->y = (s16)(D_800AB08A[i][0] + ofsY);
        spr->clut = (u16)getClut(0x100, 0x1F0);
        addPrimToList(ot, spr);
        spr += 2;
    } while (i != 0);
    addPrimToList(ot, (struct SPRT *)((gCbufId[0] * 0xC) + D_800D6B00));
}
