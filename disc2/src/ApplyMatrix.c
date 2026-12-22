/**
 * Applies a rotation matrix to a vector using the GTE and stores the resulting short vector.
 */
void *ApplyMatrix(void *matrix, void *vec, void *out) {
    void *outPtr;
    void *result;

    outPtr = out;
    gte_SetRotMatrix_lib(matrix);
    gte_ldv0(vec);
    gte_nop();
    gte_rtv0_b();
    gte_stsv_a2(outPtr);
    gte_move_v0_a2(result, outPtr);
    return result;
}
