typedef struct {
    u8 pad00[2];
    u16 dispY;
    u8 pad04[0x48];
    u16 prevWidth;
    u16 savedWidth;
    u16 yOffset;
    u8 pad52[2];
    u16 dmaSize;
    u16 dmaBusy;
} VmDisp;

typedef struct {
    s32 quantBuf[2];
    s32 outBuf;
    u8 pad0C[5];
    u8 bufIdx;
} VmWork;

extern VmDisp gVmDisp;
extern VmWork gVmWork;
extern u16 gVmSliceUploadYBase;
extern u16 gVmSliceUploadY;
extern u16 D_800D75DA;
extern s16 gVmDispBufInvert;
extern u8 gCbufId;
extern u16 gMovieIsrgb24;

void mdecStartOutDmaWrapper(s32 arg0, u16 arg1);
s32 setupMdecQuantTable(s32 arg0, u16 arg1);
s32 mdecInSync(s32 arg0);

/**
 * Configures the VM movie decoder/display for the current frame. Copies the
 * previous display width, selects the display Y offset from the current buffer
 * and mode, then loads the MDEC quant table and starts output DMA.
 */
void setupVmDecodeFrame(void) {
    VmDisp *disp;
    VmWork *work;
    s16 mode;

    work = &gVmWork;
    disp = &gVmDisp;
    gVmSliceUploadY = gVmSliceUploadYBase;
    mode = gVmDispBufInvert;
    if (mode == 0) {
        s32 bufActive;
        bufActive = gCbufId != 0;
        gVmDisp.dispY = -bufActive & 0xF0;
    } else {
        s32 bufInactive;
        bufInactive = gCbufId == 0;
        gVmDisp.dispY = -bufInactive & 0xF0;
    }
    disp->dmaBusy = 0;
    disp->dispY = disp->dispY + disp->yOffset;
    setupMdecQuantTable(work->quantBuf[work->bufIdx], gMovieIsrgb24);
    mdecStartOutDmaWrapper(work->outBuf, disp->dmaSize);
    mdecInSync(0);
}
