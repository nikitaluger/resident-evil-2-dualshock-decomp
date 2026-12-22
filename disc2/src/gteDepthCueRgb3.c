/**
 * Applies GTE depth cue to three RGB colors and stores the resulting RGB values.
 * Loads the three input colors and depth parameter, runs DPCT, then writes the
 * depth-cued RGB outputs.
 */
void gteDepthCueRgb3(u32 *r0, u32 *r1, u32 *r2, s32 depth, u32 * volatile outR0, u32 * volatile outR1, u32 * volatile outR2) {
    u32 *p4;
    u32 *p5;
    u32 *p6;
    gte_ldrgb3(r0, r1, r2);
    gte_lddp(depth);
    gte_dpct_wait();
    gte_ldarg_t0(p4, outR0);
    gte_ldarg_t1(p5, outR1);
    gte_ldarg_t2(p6, outR2);
    gte_strgb3(p4, p5, p6);
}
