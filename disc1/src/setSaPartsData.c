/* Sets SA (skeletal animation) head pointers per PARTS_W entry from a bitmask of which parts have animation data; walks the parts array, linking each part's SA head to the next data block when its bit is set */ void setSaPartsData(u8 *pWork, u32 *pSaData) {
    u32 *pBits;
    u32 bitNo;
    u32 **ppHead;
    u32 partsCnt;

    *(u32 **)(pWork + 0x1BC) = pSaData;
    pBits = pSaData;
    if (*pBits != 0) {
        bitNo = 0;
        pSaData = pSaData + 3;
        ppHead = (u32 **)(*(u8 **)(pWork + 0x198) + 0x88);
        partsCnt = *(u32 *)(*(u8 **)(pWork + 0x14) - 4) >> 1;
        do {
            *ppHead = NULL;
            if ((*pBits & 1 << bitNo) != 0) {
                *ppHead = pSaData;
                pSaData += pSaData[2] + 3;
            }
            ppHead = ppHead + 43;
            partsCnt--;
            bitNo++;
        } while (partsCnt != 0);
    }
}
