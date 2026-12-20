/* adapted from similar verified C in func_80094D58 (matched), with its names changed by decompdecomp */
extern s32 *pMdecOutDmaChcr;
extern s32 D_80012824;
s32 mdecSyncTimeout(s32 *arg0);

s32 func_80094DF0(void) {
    volatile s32 sp10;

    sp10 = 0x100000;
    if ((*pMdecOutDmaChcr & 0x1000000) != 0) {
        do {
            sp10 -= 1;
            if (sp10 == -1) {
                mdecSyncTimeout(&D_80012824);
                return -1;
            }
        } while ((*pMdecOutDmaChcr & 0x1000000) != 0);
    }
    return 0;
}
