/** Switches the current stack to the R3000 scratchpad RAM (SPAD).
 *
 * Sets the SPAD bit in the system flags word, saves the current stack pointer
 * to gSavedMainSp and then moves $sp into the scratchpad at 0x1F8003FC. Callers
 * run small hot routines on this stack instead of main RAM.
 */
void setStackToSpad(void) {
    spad_set_stack_body();
}
