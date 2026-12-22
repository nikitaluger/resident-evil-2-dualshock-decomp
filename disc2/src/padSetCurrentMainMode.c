/* identical to setupPadWritePort in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 padPortBeginCmd();
extern s32 (*gPadWritePort)();

/**
 * Sets the main mode of the current pad write port: fetches the port from gPadWritePort and starts a
 * command exchange with the low bytes of mode and param. The first argument is unused.
 */
void padSetCurrentMainMode(s32 unused, s32 mode, s32 param) {
    padPortBeginCmd(gPadWritePort(), mode & 0xFF, param & 0xFF);
}
