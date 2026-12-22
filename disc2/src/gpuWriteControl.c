/* identical to func_80092330 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 *gpuControlPort;
extern char gGpuControlShadow[];

/**
 * Writes a GPU control-register command word to the control port and mirrors its low byte in the
 * control shadow table.
 */
void gpuWriteControl(u32 cmd) {
    *gpuControlPort = cmd;
    *(gGpuControlShadow + (cmd >> 0x18)) = (s8) cmd;
}
