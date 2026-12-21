extern void *intcBase;
extern s32 rcntMask[];

/**
 * Clears the interrupt-mask bit belonging to the given root counter (spec) in the PSX interrupt
 * controller, so that source stops raising an IRQ. Always returns 1.
 */
s32 StopRCnt(s32 spec) {
    s32 *intc = (s32 *)intcBase;
    s32 newMask;
    u32 offset;
    offset = (spec & 0xFFFF) << 2;
    stack_95968_mask(newMask, intc, offset);
    intc[1] = newMask;
    return 1;
}
