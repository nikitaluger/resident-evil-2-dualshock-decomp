/**
 * Applies a rotation matrix to a vector with the GTE (PsyQ libgte ApplyMatrix): loads the matrix and
 * vector, runs RTV0, stores the transformed vector to out, and returns out.
 */
void *ApplyMatrix(void *m, void *v, void *out) {
    void *result;
    gte_SetRotMatrix_lib(m);
    gte_ldv0(v);
    gte_nop();
    gte_rtv0_b();
    gte_stlvnl(out);
    gte_move_v0_a2(result, out);
    return result;
}
