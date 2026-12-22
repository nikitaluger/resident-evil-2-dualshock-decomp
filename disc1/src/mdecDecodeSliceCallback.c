extern u16 gVmDisp[];
extern s32 stCdIntrFlag;
extern s32 gVmDecodeBuffer;
extern u16 gVmSliceUploadY;
extern u16 gVmSliceHeight;
extern u16 gVmSliceDmaSize;
extern u16 gVmSliceCount;
extern u16 gVmSliceTotal;
extern s8 gVmDecodeComplete;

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
    disp[0] = gVmSliceUploadY;
    LoadImage(disp, gVmDecodeBuffer);
    sliceCount = gVmSliceCount + 1;
    gVmSliceCount = sliceCount;
    if (sliceCount < gVmSliceTotal) {
        gVmSliceUploadY += gVmSliceHeight;
        mdecStartOutDmaWrapper(gVmDecodeBuffer, gVmSliceDmaSize);
        return;
    }
    gVmDecodeComplete = 1;
}
