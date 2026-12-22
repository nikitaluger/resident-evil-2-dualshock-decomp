/* identical to func_8007918C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Busy-wait delay used around SPU accesses: it spins 0x3C iterations doing dummy volatile multiply/add
 * work so the sound chip has time to settle. The volatile work array and the bare read on the last
 * line are there to keep the loop from being optimised away.
 */
void spuDelay(void) {
    volatile s32 delayWork[2];

    delayWork[1] = 0xD;
    delayWork[0] = 0;
    while (delayWork[0] < 0x3C) {
        delayWork[1] *= 0xD;
        delayWork[0] += 1;
        delayWork[0];
    }
}
