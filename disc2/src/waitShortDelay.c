/**
 * Busy-waits for a short fixed period by running the 0x31FFFF-iteration delay loop; used where a small
 * hardware settling delay is needed.
 */
void waitShortDelay(void) {
    delay_loop_31ffff();
}
