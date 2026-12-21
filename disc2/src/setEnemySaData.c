/* identical to func_8004B3B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void setEnemySaData(u8 *pEm, u32 *pSa) {
    u32 *pBits;
    u32 Bit_no;
    u32 **ppHead;
    u32 Parts_cnt;

    *(u32 **)(pEm + 0x1BC) = pSa;
    pBits = pSa;
    if (*pBits != 0) {
        Bit_no = 0;
        pSa = pSa + 3;
        ppHead = (u32 **)(*(u8 **)(pEm + 0x198) + 0x88);
        Parts_cnt = *(u32 *)(*(u8 **)(pEm + 0x14) - 4) >> 1;
        do {
            *ppHead = NULL;
            if ((*pBits & 1 << Bit_no) != 0) {
                *ppHead = pSa;
                pSa += pSa[2] + 3;
            }
            ppHead = ppHead + 43;
            Parts_cnt--;
            Bit_no++;
        } while (Parts_cnt != 0);
    }
}
