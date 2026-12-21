/* identical to func_80076B60 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void fixupTmdObjectBases(s32 *arg0);
void copyWords16(void *dst, void *src, u32 size);

/** Sets the texture page (CTP) and CLUT (CCL) of every primitive in a TMD
 * model object array.  When Mode is 0 it also relocates the primitive data
 * block down from 0x8018FFF0 and patches each object's prim-base pointer.
 * Returns the TMD object ID. */
u32 setTmdTexture(u32 mode, u32 *pTmdHdr, u32 ctp, u32 ccl) {
    u32 *pPrim;
    u32 *primBase;
    u32 *pTmdObj;
    u32 objIdx;
    u32 nObj;
    u32 nPoly;
    u32 primLen;
    u32 primTotalSize;
    u32 *pObjRec;
    u32 tmdId;

    tmdId = pTmdHdr[0];
    fixupTmdObjectBases(pTmdHdr + 1);
    nObj = pTmdHdr[2];
    pTmdHdr += 3;
    pTmdObj = pTmdHdr;
    primBase = (u32 *)pTmdObj[6];
    primTotalSize = 0;
    ctp <<= 16;
    ccl <<= 22;
    for (objIdx = 0; objIdx < nObj; objIdx++) {
        pObjRec = pTmdObj + 5;
        pPrim = (u32 *)pObjRec[objIdx * 7 + 1];
        nPoly = pObjRec[objIdx * 7];
        primLen = (objIdx & 1) + 3;
        primTotalSize += primLen * nPoly * 4;
        while (nPoly) {
            pPrim[1] += ctp;
            pPrim[0] += ccl;
            pPrim += primLen;
            nPoly--;
        }
    }
    if (mode == 0) {
        pPrim = (u32 *)(0x8018FFF0 - primTotalSize);
        copyWords16(pPrim, primBase, primTotalSize);
        for (objIdx = 0; objIdx < nObj; objIdx++) {
            pObjRec = pTmdObj + 5;
            pObjRec[objIdx * 7 + 1] = (u32)pPrim;
            nPoly = pObjRec[objIdx * 7];
            primLen = (objIdx & 1) + 3;
            pPrim += primLen * nPoly;
        }
    }
    return tmdId;
}
