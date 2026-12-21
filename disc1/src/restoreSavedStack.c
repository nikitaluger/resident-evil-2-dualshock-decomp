extern u32 gSystemFlg;
extern u32 gSpadReturnStack;

/**
 * Switches back from the scratchpad stack: sets the spad-stack bit (0x10000000) in gSystemFlg and
 * loads $sp from gSpadReturnStack, the caller stack pointer saved by setSpadStack2. Counterpart of
 * switchToSpadStack.
 */
void restoreSavedStack(void) {
    spad_reset_stack2_body();
}
