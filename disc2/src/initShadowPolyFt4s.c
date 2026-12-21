/* identical to initShadowPolyFt4s in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gShadowWork[];
void memCopyBytes(u8 *arg0, u8 *arg1, s32 arg2);
s32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 computeClut(s32 arg0, s32 arg1);
void setSemiTrans(u8 *arg0, s32 arg1);
void setPolyFt4(u8 *arg0);

/* Builds 50 textured PolyFt4 shadow primitives into GPU packet buffers from a tpage/clut table. */ void initShadowPolyFt4s(void) {
    u8 *work;
    u8 *tpageTable;
    u32 count;
    u8 *prim;
    u16 tpage;

    work = gShadowWork;
    count = 0x32;
    tpageTable = gShadowWork + 0x1664;
    do {
        prim = work + 0x18;
        work[0x0E] = 0;
        *(u32 *)(prim + 4) = 0x808080;
        setPolyFt4(prim);
        setSemiTrans(prim, 1);
        tpage = getTPage(1, 2, (tpageTable[0] - 0xE) << 6, 0x100);
        *(u16 *)(prim + 0x16) = tpage;
        tpage = computeClut(0, tpageTable[1] + 0x1E2);
        *(u16 *)(prim + 0x0E) = tpage;
        prim[0x0C] = 0x62;
        prim[0x0D] = 0xE1;
        prim[0x14] = 0x7E;
        prim[0x15] = 0xE1;
        prim[0x1C] = 0x62;
        prim[0x1D] = 0xFF;
        prim[0x24] = 0x7E;
        prim[0x25] = 0xFF;
        memCopyBytes(prim + 0x28, prim, 0x28);
        work += 0x68;
        count--;
    } while (count != 0);
}
