/* identical to func_800960E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 setPadPortTransferParams();
extern s32 (*gPadWritePort)();

/**
 * Fetches the active pad write port and configures its transfer buffer pointer and byte length.
 */
void setupPadWritePort(s32 unused0, s32 data, s32 length) {
    setPadPortTransferParams(gPadWritePort(), data, length);
}
