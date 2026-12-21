/* SPU busy-wait delay used during sound init, DMA transfers and transfer waits. */ void spuDelay(void) {
    volatile s32 delay[2];

    delay[1] = 0xD;
    delay[0] = 0;
    while (delay[0] < 0x3C) {
        delay[1] *= 0xD;
        delay[0] += 1;
        delay[0];
    }
}
