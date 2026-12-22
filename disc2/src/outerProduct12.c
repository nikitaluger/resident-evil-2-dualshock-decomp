/* identical to func_8008DF78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * GTE wrapper: computes the outer product of the 3x3 matrix m with vector v and writes the three
 * resulting components to o.
 */
void outerProduct12(s32 *m, s32 *v, s32 *o) {
    gte_OuterProduct12_lib(m, v, o);
}
