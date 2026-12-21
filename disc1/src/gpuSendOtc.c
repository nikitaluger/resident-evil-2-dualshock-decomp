extern s32 *gDma6MadrReg;
extern s32 *gDma6BcrReg;
extern volatile s32 *gDma6ChcrReg;
extern s32 *gDmaDpcrReg;
void gpuResetTimeout(void);
s32 gpuCheckTimeout(void);

/**
 * Starts a DMA6 OTC transfer to clear/build an ordering table chain, then waits for completion with
 * timeout. Returns the entry count on success or -1 on timeout.
 */
s32 gpuSendOtc(s32 ot, s32 count) {
    s32 offset;

    *gDmaDpcrReg |= 0x08000000;
    *gDma6ChcrReg = 0;
    offset = (count * 4) - 4;
    *gDma6MadrReg = ot + offset;
    *gDma6BcrReg = count;
    *gDma6ChcrReg = 0x11000002;
    gpuResetTimeout();
    if (*gDma6ChcrReg & 0x01000000) {
        do {
            if (gpuCheckTimeout() != 0) {
                return -1;
            }
        } while (*gDma6ChcrReg & 0x01000000);
    }
    return count;
}
