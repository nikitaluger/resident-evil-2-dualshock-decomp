/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gGpuDataReg;
extern s32 *gGpuStatusReg;

/**
 * Reads a GPU GP1 info register by writing the index to GP1 and returning the 24-bit value from GP0.
 */
s32 readGpuInfo(s32 infoIndex) {
    *gGpuStatusReg = infoIndex | 0x10000000;
    return *gGpuDataReg & 0xFFFFFF;
}
