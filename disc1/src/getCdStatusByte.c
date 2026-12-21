/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdStatusByte;

/* Returns the CD status byte sitting right after gCdPosition in the CD status block. */ u8 getCdStatusByte(void) {
    return gCdStatusByte;
}
