/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 keyTrigger;

s32 isActionInputPressed(void) {
    return (keyTrigger & 0x34F) != 0;
}
