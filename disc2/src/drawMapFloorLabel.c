/* identical to func_8006DCC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 checkBitFlag();
s32 addPrimitive();
extern u8 gMapFloorLabelTable[];
extern u8 D_800A9AD9[];
extern u8 D_800A9ADA[];
extern u8 gDrawBufferId[];
extern s32 gGameStatusFlag;
extern char D_800D48DC[];
extern u8 D_800D5BC2[];
extern u8 D_800D5BD1;
extern char gMapDrawMode[];

/**
 * Draws the floor/room labels of the map screen: for each of the 14 map rows it builds a coloured
 * sprite primitive and links it into the ordering table when the row belongs to the current map page
 * and its room flags allow it, then links the current floor-name sprite. A global status bit switches
 * between the normal and the debug (fully explored) map display.
 */
void drawMapFloorLabel(void) {
    void *prim;
    void *ot;
    u32 rowsLeft;
    u32 entryOfs;
    u8 *cbuf;

    ot = (void *) ((u8 *) gDrawBufferId - 0x23E8 + (gDrawBufferId[0] << 5));
    prim = (void *) 0x8019C000;
    rowsLeft = 0xE;
    if (gDrawBufferId[0] != 0) {
        prim = (void *) 0x8019C014;
    }
    cbuf = gDrawBufferId;
    do {
        rowsLeft--;
        if (D_800D5BD1 != 0) {
            *(u8 *) ((s8 *) prim + 4) = 0x80;
            *(u8 *) ((s8 *) prim + 5) = 0x80;
            *(u8 *) ((s8 *) prim + 6) = 0x80;
        } else {
            *(u8 *) ((s8 *) prim + 4) = 0x50;
            *(u8 *) ((s8 *) prim + 5) = 0x50;
            *(u8 *) ((s8 *) prim + 6) = 0x50;
        }
        if (checkBitFlag((s32) &D_800D48DC, (u32) D_800D5BC2[0]) != 0) {
            entryOfs = rowsLeft * 8;
            if ((D_800A9AD9[entryOfs] == D_800D5BC2[0]) && (checkBitFlag((s32) (D_800D48DC + 0x110), (u32) gMapFloorLabelTable[entryOfs]) == 0)) {
                if ((gGameStatusFlag & 0x40000000) == 0) {
                    if ((D_800A9ADA[entryOfs] & 0x40) == 0) {
                        addPrimitive(ot, prim);
                    }
                } else {
                    if (((s32) gGameStatusFlag < 0) && ((D_800A9ADA[entryOfs] & 0x40) != 0)) {
                        goto next_row;
                    }
                    if ((D_800A9ADA[entryOfs] & 0x80) == 0) {
                        addPrimitive(ot, prim);
                    }
                }
            }
        }
next_row:
        prim += 0x28;
    } while (rowsLeft != 0);
    addPrimitive(ot, cbuf[0] * 0xC + gMapDrawMode);
}
