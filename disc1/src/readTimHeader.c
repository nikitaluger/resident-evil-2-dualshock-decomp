s32 getDebugPrintLevel(void);
s32 biosA0Printf(s32 *fmt, u32 value);
extern s32 timDbgFmtId;
extern s32 timDbgFmtMode;
extern s32 timDbgFmtAddr;

/**
 * Parses a TIM image header: validates the TIM id, records the mode word plus the
 * CLUT and image data pointers in the caller's info array, and returns the header
 * size in 32-bit words so ReadTIM can advance past it.
 */
s32 readTimHeader(u32 *timPtr, u32 *timInfo) {
    s32 clutWords;
    u32 imageWords;

    if (*timPtr++ != 0x10) {
        return -1;
    }
    timInfo[0] = *timPtr++;
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&timDbgFmtId, 0x10);
    }
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&timDbgFmtMode, timInfo[0]);
    }
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&timDbgFmtAddr, (u32) timPtr);
    }
    if (timInfo[0] & 8) {
        clutWords = *timPtr >> 2;
        timInfo[1] = (u32) (timPtr + 1);
        timInfo[2] = (u32) (timPtr + 3);
        timPtr += clutWords;
    } else {
        clutWords = 0;
        timInfo[1] = 0;
        timInfo[2] = 0;
    }
    imageWords = *timPtr;
    timInfo[3] = (u32) (timPtr + 1);
    timInfo[4] = (u32) (timPtr + 3);
    imageWords >>= 2;
    imageWords += 2;
    return clutWords + imageWords;
}
