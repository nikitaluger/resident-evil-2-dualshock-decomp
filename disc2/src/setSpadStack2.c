extern u32 gSystemFlg;
extern u32 D_800CE554;
extern u32 D_800C3C28;

/* Saves the current stack pointer, clears the sysFlag bit that marks the stack as living in the scratchpad, and switches the stack to the saved non-scratchpad one (used by loadPlayerModel when leaving scratchpad-resident code). */ void setSpadStack2(void) {
    spad_set_stack2_body();
}
