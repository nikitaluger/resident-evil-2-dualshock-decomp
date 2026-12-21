/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gMainPadSettings;
extern s16 gPadRepeatTiming;

/**
 * Sets the pad button-repeat mask and timing parameters. The timing packs the initial repeat delay and
 * repeat interval into a single 16-bit value.
 */
void setPadRepeat(s32 buttonMask, s16 repeatTiming) {
    gMainPadSettings = buttonMask;
    gPadRepeatTiming = repeatTiming;
}
