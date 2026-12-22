extern u32 gSystemFlg;
extern u32 D_800C3C28;

/**
 * Restores the main stack: clears the scratchpad-stack bit (0x10000000) in gSysFlag and reloads the
 * saved stack pointer from gSavedMainSp. Used when leaving code that ran on the scratchpad stack.
 */
void resetStackFromSpad(void) {
    spad_reset_stack_body();
}
