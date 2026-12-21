/* adapted from similar verified C in RotMatrixYXZ in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 D_800ADE68[];

/**
 * Builds a rotation matrix from XYZ Euler angles using the sin/cos table, storing the result in the
 * output matrix.
 */
void *func_8008E1AC(void *m, void *r) {
    void *ret;
    rte_rot484_body(m, r, ret);
    return ret;
}
