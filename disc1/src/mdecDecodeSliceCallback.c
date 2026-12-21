extern u16 gVmDisp[];
extern s32 stCdIntrFlag;
extern s32 D_800D7678;
extern u16 D_800D7626;
extern u16 D_800D762A;
extern u16 D_800D762C;
extern u16 D_800D762E;
extern u16 D_800D7630;
extern s8 D_800D7684;

void StCdInterrupt(void);
void LoadImage(u16 *arg0, s32 arg1);
void mdecStartOutDmaWrapper(s32 arg0, u16 arg1);

/**
 * MDEC decode callback for one movie slice. Optionally finalizes the previous
 * decode state, uploads the decoded slice to VRAM, then either advances to the
 * next slice or marks the movie decode as complete.
 */
void mdecDecodeSliceCallback(void) {
    u16 sliceCount;
    u16 *disp;

    disp = gVmDisp;
    if (stCdIntrFlag != 0) {
        StCdInterrupt();
        stCdIntrFlag = 0;
    }
    disp[0] = D_800D7626;
    LoadImage(disp, D_800D7678);
    sliceCount = D_800D762E + 1;
    D_800D762E = sliceCount;
    if (sliceCount < D_800D7630) {
        D_800D7626 += D_800D762A;
        mdecStartOutDmaWrapper(D_800D7678, D_800D762C);
        return;
    }
    D_800D7684 = 1;
}
