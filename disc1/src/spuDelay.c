void spuDelay(void) {
    volatile s32 sp0[2];

    sp0[1] = 0xD;
    sp0[0] = 0;
    while (sp0[0] < 0x3C) {
        sp0[1] *= 0xD;
        sp0[0] += 1;
        sp0[0];
    }
}
