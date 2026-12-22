/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gGpuControlShadow[];

/**
 * Returns the byte at the given index from the GPU control shadow table.
 */
u8 getGpuControlShadowByte(s32 index) {
    return *(gGpuControlShadow + index);
}
