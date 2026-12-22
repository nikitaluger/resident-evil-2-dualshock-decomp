extern u8 gTitleAnimCounter[];
extern u8 gTitleAnimStep;

/**
 * Advances the title-screen animation counter by the current step. The counter
 * ping-pongs: when it wraps to 0 or reaches 0x31 the step is negated.
 */
void updateTitleAnimCounter(void) {
    u32 counter;
    u8 next;

    next = gTitleAnimCounter[0] + gTitleAnimStep;
    gTitleAnimCounter[0] = next;
    counter = next & 0xFF;
    if ((counter == 0) || (counter >= 0x31U)) {
        s32 step = gTitleAnimStep;
        step = (step << 24) >> 24;
        gTitleAnimStep = (u8)-step;
    }
}
