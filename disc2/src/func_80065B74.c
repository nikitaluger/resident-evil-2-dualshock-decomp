/* identical to func_80065B9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800CFDD0;
extern u16 D_800D4B3C;
s32 func_80015910(u8 *arg0, u8 *arg1);

u32 func_80065B74(register u8 *pEm, register s32 Down_life, register u32 Mode) {
    u8 *pSpl;

    pSpl = D_800CFDD0;
    if (pSpl[0x1D3] != 0) {
        return pSpl[0x1D3];
    }
    *(s16 *)(pSpl + 0x156) -= Down_life;
    D_800D4B3C -= Down_life;
    *(s32 *)(pSpl + 4) = 2;
    if (Mode & 2) {
        *(s8 *)(pSpl + 5) = 2;
    }
    *(u8 *)(pSpl + 5) += func_80015910(pEm, pSpl);
    if (Mode & 1) {
        if (*(s16 *)(pSpl + 0x156) < 0) {
            *(s16 *)(pSpl + 0x156) = 0;
            D_800D4B3C = 0;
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
