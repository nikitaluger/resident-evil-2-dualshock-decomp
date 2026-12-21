extern u8 gTitleBlinkCounter[];
extern u8 gTitleBlinkStep;

/**
 * Advances the title menu blink counter by the blink step and flips the step's sign once the counter
 * wraps at 0 or reaches 0x31, producing the pulsing menu text.
 */
void updateTitleMenuBlink(void) {
    u32 blinkCounterU;
    u8 blinkCounter;
    s8 neg;

    blinkCounter = gTitleBlinkCounter[0] + gTitleBlinkStep;
    gTitleBlinkCounter[0] = blinkCounter;
    blinkCounterU = blinkCounter & 0xFF;
    if ((blinkCounterU == 0) || (blinkCounterU >= 0x31U)) {
        s32 step = gTitleBlinkStep;
        step = (step << 24) >> 24;
        gTitleBlinkStep = (u8)-step;
    }
}
