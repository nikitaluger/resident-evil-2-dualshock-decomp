void cutChange(u8);
u32 Hit_ck_point4(s8 *, s8 *);
extern s32 gGame;
extern void *pCcutNext;
extern u8 gNextCutNo;

/**
 * Checks room cut-trigger entries for the current next cut against the player's floor and position,
 * then applies the matching target cut. If none match, optionally falls back to the default next cut
 * when forced. Returns 1 when a cut change is triggered, else 0.
 */
s32 cutCheck(s32 flg) {
    s32 *pGame = &gGame;
    u8 cutFloor;
    u8 targetCut;
    u8 *pCut;

    pCut = (u8 *)pCcutNext + 0x14;
    if (pCut[2] == gNextCutNo) {
        do {
            if (pCut[0] != 0) {
                cutFloor = pCut[1];
                if (cutFloor == 0xFF || cutFloor == *(u8 *)((u8 *)pGame + 0x3B16)) {
                    if (Hit_ck_point4((s8 *)((u8 *)pGame + 0x3A48), (s8 *)pCut) != 0) {
                        targetCut = pCut[3];
                        goto block_11;
                    }
                }
            }
            pCut += 0x14;
        } while (pCut[2] == *(u8 *)((u8 *)pGame + 0x3A0A));
    }
    if (flg == 0) {
        return 0;
    }
    targetCut = *(u8 *)((u8 *)pGame + 0x3A0A);
block_11:
    cutChange((s8) targetCut);
    return 1;
}
