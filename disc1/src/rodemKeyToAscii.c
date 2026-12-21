/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Converts a rodem key code to an ASCII character: masks the low byte and adds 0x3F; called by updateRodemInput. */ s32 rodemKeyToAscii(s32 keyCode) {
    return (keyCode & 0xFF) + 0x3F;
}
