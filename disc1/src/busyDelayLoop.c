/**
 * Runs a fixed-count busy-wait delay loop (0x320000 iterations) used by the low-level SDK/kernel code.
 */
void busyDelayLoop(void) {
    delay_loop_31ffff();
}
