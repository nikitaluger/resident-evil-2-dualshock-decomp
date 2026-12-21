/* GTE color interpolation: loads the level vector into V0, the diffuse color into the color register, runs INTPL and stores the interpolated RGB to the output vector. */ void gteInterpColor(u32 *p, s32 rgb, u32 *o) {
    gte_ldlvl(p);
    gte_lddp(rgb);
    gte_intpl_wait();
    gte_strgb(o);
}
