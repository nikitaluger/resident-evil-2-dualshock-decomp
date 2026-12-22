/* identical to func_8008DEC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Interpolates a color vector by the depth-cue coefficient using GTE INTPL and stores the resulting
 * RGB.
 */
void gteIntplColor(u32 *colorVec, s32 depth, u32 *outRgb) {
    gte_ldlvl(colorVec);
    gte_lddp(depth);
    gte_intpl_wait();
    gte_strgb(outRgb);
}
