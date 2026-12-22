extern u32 gSystemFlg;
extern u32 D_800CE554;

/**
 * Switches the CPU onto the scratchpad stack: sets the SPAD-stack bit (0x10000000) in gSysFlag and
 * loads the stack pointer from the saved value at D_800CE50C. Counterpart of resetStackFromSpad.
 */
void switchToSpadStack(void) {
    spad_reset_stack2_body();
}
