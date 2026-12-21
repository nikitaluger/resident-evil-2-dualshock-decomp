/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gGpuCommandLog[];

/* Returns the GPU command-log byte recorded at index arg0 (0..255); the log is filled by gpuWriteControlReg and cleared by setGpuMode. */ u8 gpuGetCommandLogByte(s32 index) {
    return *(gGpuCommandLog + index);
}
