extern u8 *D_800CFE18;
extern u16 D_800D4B84;
s32 isEnemyInFrontSector(u8 *arg0, u8 *arg1);

u32 func_80065B9C(register u8 *pEm, register s32 Down_life, register u32 Mode) {
    u8 *pSpl;

    pSpl = D_800CFE18;
    if (pSpl[0x1D3] != 0) {
        return pSpl[0x1D3];
    }
    *(s16 *)(pSpl + 0x156) -= Down_life;
    D_800D4B84 -= Down_life;
    *(s32 *)(pSpl + 4) = 2;
    if (Mode & 2) {
        *(s8 *)(pSpl + 5) = 2;
    }
    *(u8 *)(pSpl + 5) += isEnemyInFrontSector(pEm, pSpl);
    if (Mode & 1) {
        if (*(s16 *)(pSpl + 0x156) < 0) {
            *(s16 *)(pSpl + 0x156) = 0;
            D_800D4B84 = 0;
        }
        return 0;
    }
    if (Mode == 0) {
        if (*(s16 *)(pSpl + 0x156) < 0) {
            *(s32 *)(pSpl + 4) = 3;
            return 2;
        }
        return 0;
    }
}
