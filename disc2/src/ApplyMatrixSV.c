/**
 * Applies a rotation matrix to a short 3D vector through the GTE and writes the resulting long vector
 * (three 32-bit components) to result; returns result.
 */
void *ApplyMatrixSV(void *matrix, void *vector, void *result) {
    void *ret;
    gte_SetRotMatrix_lib(matrix);
    gte_ldv0(vector);
    gte_nop();
    gte_rtv0_b();
    gte_stlvnl(result);
    gte_move_v0_a2(ret, result);
    return ret;
}
