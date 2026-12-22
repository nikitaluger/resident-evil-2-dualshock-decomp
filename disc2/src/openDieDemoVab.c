/* identical to openDieDemoVab in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s16 ssVabOpenHeadSticky();
s32 releaseVabSlot();
s32 ssVabTransBody();
s32 biosMemcpy();
extern s8 gCoreSeVabId[];
extern s32 D_800D7568;
extern s32 D_800DBB40;
extern char D_801FA9F8[];

/**
 * Opens the death-demo VAB sound bank: loads its header into the sound work area, closes any
 * previously open bank, retries opening the header until it succeeds, then transfers the bank body.
 */
void openDieDemoVab(s32 workOffset) {
    u32 vabBase;
    s8 vabId;
    s8 *pVabId;

    vabBase = 0x801FAA00;
    biosMemcpy(vabBase, 0x801A4220, workOffset);
    pVabId = gCoreSeVabId;
    D_800D7568 = *(s32 *)(workOffset + 0x801FA9F8) + vabBase;
    if (*pVabId >= 0) {
        releaseVabSlot(*pVabId);
        *pVabId = -1;
    }
    D_800DBB40 = vabBase;
    do {
        vabId = ssVabOpenHeadSticky(D_800D7568, 4, 0x1020);
        gCoreSeVabId[0] = vabId;
    } while (vabId == -1);
    ssVabTransBody(0x801A4E88, gCoreSeVabId[0]);
}
