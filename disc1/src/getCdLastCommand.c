/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
u8 getCdLastCommandByte(void); /* matched callee */
/**
 * Returns the last CD command byte as an s32 (zero-extended). Used as a callable getter/thunk (no
 * direct callers).
 */
s32 getCdLastCommand(void) {
    return getCdLastCommandByte() & 0xFF;
}
