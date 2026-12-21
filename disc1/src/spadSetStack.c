extern u32 gSystemFlg;
extern u32 gSpadSavedStack;

/**
 * Switches to the scratchpad stack: saves the current $sp in gSpadSavedStack, marks scratchpad use in
 * gSystemFlg and points $sp at 0x1F8003FC. Paired with switchToSpadStack, which restores the stack; used
 * around drawing code that needs the scratchpad.
 */
void spadSetStack(void) {
    spad_set_stack_body();
}
