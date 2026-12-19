extern s32 SinCosTable[];

/**
 * Builds a rotation matrix from XYZ Euler angles using the sin/cos table, storing the result in the
 * output matrix.
 */
void *RotMatrixYXZ(void *m, void *r) {
    void *ret;
    rte_rot484_body(m, r, ret);
    return ret;
}
