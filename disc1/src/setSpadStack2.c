extern u32 gSystemFlg;
extern u32 gSpadReturnStack;
extern u32 gSpadSavedStack;

/**
 * Switches the CPU stack to the scratchpad (SPAD) stack: saves the current $sp, clears the
 * scratchpad-stack bit in the system flags and loads $sp from the spad stack pointer. Paired with
 * resetSpadStack2, which restores the saved stack.
 */
void setSpadStack2(void) {
    spad_set_stack2_body();
}
