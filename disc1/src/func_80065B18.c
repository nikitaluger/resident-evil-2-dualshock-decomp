extern u8 *pNearEnemy0[];
extern u8 *pPlayerEnemy;

u32 func_80065B18(u8 *pEm, u8 *pYo) {
    u32 found_pl;
    u8 *pNear;
    u8 **ppNear;
    s32 idx;
    u8 *pRet;
    u8 **ppPl;

    found_pl = 0;
    pRet = NULL;
    idx = 2;
    ppPl = &pPlayerEnemy;
    ppNear = pNearEnemy0;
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
        return (u32)pPlayerEnemy;
    }
    return 0;
}
