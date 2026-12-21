extern u32 gSystemFlg;
extern u32 gSpadSavedStack;

/**
 * Switches the CPU stack to the scratchpad stack stored in gSpadSavedStack and clears the spad-stack
 * bit (0x10000000) in gSystemFlg. Same stack switch as setSpadStack2, without first saving the current
 * $sp.
 */
void switchToSpadStack(void) {
    spad_reset_stack_body();
}
