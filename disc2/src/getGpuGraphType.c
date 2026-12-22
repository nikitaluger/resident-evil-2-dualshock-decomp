/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gGpuEnv;

/**
 * Returns the graphics-system type (0 = NTSC, 1 = PAL, ...) cached in the GPU environment block by
 * resetGraph; several GPU setup routines branch on it to pick texture-page and display settings.
 */
u8 getGpuGraphType(void) {
    return gGpuEnv;
}
