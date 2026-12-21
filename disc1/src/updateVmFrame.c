typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u16 unk10;
} VmFrameInfo;

typedef struct {
    u16 curFrame;
    u16 prevFrame;
} VmFrameCursor;

extern s32 StGetNext(s32 *arg0, VmFrameInfo **arg1);
extern void setupVmDecodeFrame(void);
extern void func_80095004(s32 arg0, s32 arg1);
extern s32 freeStreamRing(s32 arg0);

extern u8 gVmWork[];
extern VmFrameCursor *gVmFramePtr;
extern s16 gVmDisp[];

/**
 * Advances the VM (movie) player by one displayed frame. It drains pending
 * frames first, giving up after 180 vsyncs and setting a work flag; then it
 * stores the new frame number, checks it against the wrap range, toggles the
 * double-buffer selector and updates the display parameters for the frame.
 * Returns 1 when the frame number left the valid range, else 0.
 */
s32 updateVmFrame(void) {
    s32 frameId;
    VmFrameInfo *pFrame;
    s32 frameNo;
    s32 outOfRange;
    u32 waitCount;
    u8 *pVmWork;
    s16 *pVmDisp;
    s32 one;

    waitCount = 0;
    pVmWork = gVmWork;
    pVmDisp = gVmDisp;
    one = 1;
    while (StGetNext(&frameId, &pFrame) != 0) {
        vsyncService(0);
        waitCount++;
        if (waitCount >= 0xB4U) {
            *(s8 *)(pVmWork + 0x15) = one;
            return 2;
        }
    }
    frameNo = pFrame->unk8;
    gVmFramePtr->curFrame = (u16)frameNo;
    if ((u32)(frameNo & 0xFFFF) >= *(u16 *)(pVmWork + 0xC) || (u32)(frameNo & 0xFFFF) < gVmFramePtr->prevFrame) {
        outOfRange = 1;
    } else {
        outOfRange = 0;
    }
    gVmFramePtr->prevFrame = gVmFramePtr->curFrame;
    setupVmDecodeFrame();
    *(u8 *)(pVmWork + 0x11) ^= 1;
    pVmDisp[0x26] = -(pFrame->unk10 != 0x140) & 0x30;
    pVmDisp[0x2C] = (u32)(pFrame->unk10 + 8) >> 4;
    func_80095004(frameId, *(s32 *)(pVmWork + (*(u8 *)(pVmWork + 0x11) * 4)));
    freeStreamRing(frameId);
    return outOfRange;
}
