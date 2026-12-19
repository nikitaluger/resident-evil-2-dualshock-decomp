/* identical to func_80076B60 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8002CFF4(u32 *p);
void func_80010778(void *dst, void *src, u32 size);

u32 func_80076B18(u32 Mode, u32 *pTmd_adr, u32 Ctp, u32 Ccl) {
    u32 *pPrim;
    u32 *pPrim2;
    u32 *pTmd;
    u32 i;
    u32 nObj;
    u32 nPoly;
    u32 Length;
    u32 Psize;
    u32 *pNp;
    u32 tmd_id;

    tmd_id = pTmd_adr[0];
    func_8002CFF4(pTmd_adr + 1);
    nObj = pTmd_adr[2];
    pTmd_adr += 3;
    pTmd = pTmd_adr;
    pPrim2 = (u32 *)pTmd[6];
    Psize = 0;
    Ctp <<= 16;
    Ccl <<= 22;
    for (i = 0; i < nObj; i++) {
        pNp = pTmd + 5;
        pPrim = (u32 *)pNp[i * 7 + 1];
        nPoly = pNp[i * 7];
        Length = (i & 1) + 3;
        Psize += Length * nPoly * 4;
        while (nPoly) {
            pPrim[1] += Ctp;
            pPrim[0] += Ccl;
            pPrim += Length;
            nPoly--;
        }
    }
    if (Mode == 0) {
        pPrim = (u32 *)(0x8018FFF0 - Psize);
        func_80010778(pPrim, pPrim2, Psize);
        for (i = 0; i < nObj; i++) {
            pNp = pTmd + 5;
            pNp[i * 7 + 1] = (u32)pPrim;
            nPoly = pNp[i * 7];
            Length = (i & 1) + 3;
            pPrim += Length * nPoly;
        }
    }
    return tmd_id;
}
