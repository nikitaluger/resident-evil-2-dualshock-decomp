/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gKeyTrigger;

s32 func_8001598C(void) {
    return (gKeyTrigger & 0x34F) != 0;
}
