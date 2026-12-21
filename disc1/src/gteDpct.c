/**
 * Runs the GTE DPCT command on one RGB color: loads R, G and B from three
 * source pointers plus a depth value, then writes the depth-cued result to
 * three destination pointers.
 */
void gteDpct(u32 *srcR, u32 *srcG, u32 *srcB, s32 depth, u32 * volatile dstR, u32 * volatile dstG, u32 * volatile dstB) {
    u32 *outR;
    u32 *outG;
    u32 *outB;
    gte_ldrgb3(srcR, srcG, srcB);
    gte_lddp(depth);
    gte_dpct_wait();
    gte_ldarg_t0(outR, dstR);
    gte_ldarg_t1(outG, dstG);
    gte_ldarg_t2(outB, dstB);
    gte_strgb3(outR, outG, outB);
}
