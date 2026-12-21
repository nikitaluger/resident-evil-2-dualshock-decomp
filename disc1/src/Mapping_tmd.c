void relocateTmdObjectTable(u32 *p);
void copyMem16(void *dst, void *src, u32 size);

/**
 * Maps a TMD model's primitive block: relocates the model's internal pointers, adds the texture-page
 * and colour attributes to every primitive, and in mode 0 copies the primitives into the buffer below
 * 0x80190000 and repoints each object at the copy. Returns the TMD id.
 */
u32 Mapping_tmd(u32 mode, u32 *pTmd, u32 texPage, u32 colorCode) {
    u32 *pPrim;
    u32 *pPrimSrc;
    u32 *pObjTbl;
    u32 i;
    u32 nObj;
    u32 nPoly;
    u32 primWords;
    u32 totalSize;
    u32 *pObj;
    u32 tmdId;

    tmdId = pTmd[0];
    relocateTmdObjectTable(pTmd + 1);
    nObj = pTmd[2];
    pTmd += 3;
    pObjTbl = pTmd;
    pPrimSrc = (u32 *)pObjTbl[6];
    totalSize = 0;
    texPage <<= 16;
    colorCode <<= 22;
    for (i = 0; i < nObj; i++) {
        pObj = pObjTbl + 5;
        pPrim = (u32 *)pObj[i * 7 + 1];
        nPoly = pObj[i * 7];
        primWords = (i & 1) + 3;
        totalSize += primWords * nPoly * 4;
        while (nPoly) {
            pPrim[1] += texPage;
            pPrim[0] += colorCode;
            pPrim += primWords;
            nPoly--;
        }
    }
    if (mode == 0) {
        pPrim = (u32 *)(0x8018FFF0 - totalSize);
        copyMem16(pPrim, pPrimSrc, totalSize);
        for (i = 0; i < nObj; i++) {
            pObj = pObjTbl + 5;
            pObj[i * 7 + 1] = (u32)pPrim;
            nPoly = pObj[i * 7];
            primWords = (i & 1) + 3;
            pPrim += primWords * nPoly;
        }
    }
    return tmdId;
}
