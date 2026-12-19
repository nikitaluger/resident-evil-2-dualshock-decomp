/* identical to func_80065B18 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800D7600[];
extern u8 *D_800CFD64;

u32 func_80065AF0(u8 *pEm, u8 *pYo) {
    u32 found_pl;
    u8 *pNear;
    u8 **ppNear;
    s32 idx;
    u8 *pRet;
    u8 **ppPl;

    found_pl = 0;
    pRet = NULL;
    idx = 2;
    ppPl = &D_800CFD64;
    ppNear = D_800D7600;
    do {
        pNear = *ppNear;
        if (pNear != NULL) {
            if (*ppPl == pNear) {
                ppNear++;
                found_pl = 1;
                continue;
            } else if (pYo != pNear) {
                pRet = pNear;
            }
        }
        ppNear++;
    } while (idx-- != 0);
    if (pRet != NULL) {
        return (u32)pRet;
    }
    if (found_pl != 0) {
        return (u32)D_800CFD64;
    }
    return 0;
}
