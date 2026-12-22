/* identical to OuterProduct0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * GTE wrapper: computes the outer product of the 3x3 matrix m with vector v, using the unshifted
 * variant (sf=0), and writes the three resulting components to o.
 */
void OuterProduct0(s32 *m, s32 *v, s32 *o) {
    gte_OuterProduct0_lib(m, v, o);
}
