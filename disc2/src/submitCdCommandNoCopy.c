/* identical to func_80092438 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 submitCdCommand();

/**
 * Submits a CD/DMA command with a zero payload size, so the caller's data pointer is handed to the
 * callback directly rather than copied into the command ring. Thin wrapper over submitCdCommand used
 * where the command data already lives in a stable buffer.
 */
void submitCdCommandNoCopy(s32 callback, s32 data, s32 param) {
    submitCdCommand(callback, data, 0, param);
}
