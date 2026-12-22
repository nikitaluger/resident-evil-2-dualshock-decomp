/* identical to func_8004B3B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Sets up an enemy's per-part SA data table from a packed block. saData[0] is a bitmask selecting which parts have SA data; each selected part's head pointer is linked to its data block, unselected parts are cleared. */ void setEnemySaData(u8 *pEnemy, u32 *pSaData) {
    u32 *pPartBits;
    u32 partIdx;
    u32 **ppPartSaHead;
    u32 partCount;

    *(u32 **)(pEnemy + 0x1BC) = pSaData;
    pPartBits = pSaData;
    if (*pPartBits != 0) {
        partIdx = 0;
        pSaData = pSaData + 3;
        ppPartSaHead = (u32 **)(*(u8 **)(pEnemy + 0x198) + 0x88);
        partCount = *(u32 *)(*(u8 **)(pEnemy + 0x14) - 4) >> 1;
        do {
            *ppPartSaHead = NULL;
            if ((*pPartBits & 1 << partIdx) != 0) {
                *ppPartSaHead = pSaData;
                pSaData += pSaData[2] + 3;
            }
            ppPartSaHead = ppPartSaHead + 43;
            partCount--;
            partIdx++;
        } while (partCount != 0);
    }
}
