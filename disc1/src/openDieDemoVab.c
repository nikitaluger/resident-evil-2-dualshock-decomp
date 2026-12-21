s16 SsVabOpenHeadSticky();
s32 SsVabClose();
s32 SsVabTransBody();
s32 biosA0Memcpy();
extern s8 gVabId[];
extern s32 gVabHeaderAddr;
extern s32 D_800DBB88;
extern char D_801FA9F8[];

/**
 * Loads the VAB (sound bank) used by the death-demo cutscene: prepares the VAB work area at
 * 0x801FAA00, closes any previously open bank, opens the bank selected by vabOffset (retrying until it
 * succeeds) and transfers its body to the SPU.
 */
void openDieDemoVab(s32 vabOffset) {
    u32 vabBase;
    s8 vabId;
    s8 *pVabId;

    vabBase = 0x801FAA00;
    biosA0Memcpy(vabBase, 0x801A4220, vabOffset);
    pVabId = gVabId;
    gVabHeaderAddr = *(s32 *)(vabOffset + 0x801FA9F8) + vabBase;
    if (*pVabId >= 0) {
        SsVabClose(*pVabId);
        *pVabId = -1;
    }
    D_800DBB88 = vabBase;
    do {
        vabId = SsVabOpenHeadSticky(gVabHeaderAddr, 4, 0x1020);
        gVabId[0] = vabId;
    } while (vabId == -1);
    SsVabTransBody(0x801A4E88, gVabId[0]);
}
