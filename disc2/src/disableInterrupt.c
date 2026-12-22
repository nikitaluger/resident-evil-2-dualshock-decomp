extern void *g_pIntrReg;
extern s32 gIntrMaskTable[];

/**
 * Disables one interrupt source: looks its I_MASK bit up in gIntrMaskTable by the low 16 bits of
 * intrId and clears that bit in I_MASK, leaving the other sources enabled. Returns 1.
 */
s32 disableInterrupt(s32 intrId) {
    s32 *intrReg = (s32 *)g_pIntrReg;
    s32 mask;
    u32 idx;
    idx = (intrId & 0xFFFF) << 2;
    stack_95968_mask(mask, intrReg, idx);
    intrReg[1] = mask;
    return 1;
}
