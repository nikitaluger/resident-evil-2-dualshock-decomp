/* identical to func_8008ACA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
u8 getCdStatusByte(void); /* matched callee */
/**
 * Returns the cached CD controller status, masked to its low 8 bits. Callers test individual status
 * bits (for example 0x20) to decide whether a CD command or transfer is ready.
 */
s32 cdStatus(void) {
    return getCdStatusByte() & 0xFF;
}
