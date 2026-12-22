/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gPadButtonMask;
extern s16 gPadRepeatParam;

/**
 * Sets the pad button mask and repeat/timing parameter used by menu and screen input handlers.
 */
void setPadState(s32 buttonMask, s16 repeatParam) {
    gPadButtonMask = buttonMask;
    gPadRepeatParam = repeatParam;
}
