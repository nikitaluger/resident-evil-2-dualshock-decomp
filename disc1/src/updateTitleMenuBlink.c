extern u8 gTitleBlinkCounter[];
extern u8 gTitleBlinkStep;

void updateTitleMenuBlink(void) {
    u32 temp_v0_2;
    u8 temp_v0;
    s8 neg;

    temp_v0 = gTitleBlinkCounter[0] + gTitleBlinkStep;
    gTitleBlinkCounter[0] = temp_v0;
    temp_v0_2 = temp_v0 & 0xFF;
    if ((temp_v0_2 == 0) || (temp_v0_2 >= 0x31U)) {
        s32 v = gTitleBlinkStep;
        v = (v << 24) >> 24;
        gTitleBlinkStep = (u8)-v;
    }
}
