/**
 * Thin libgte wrapper around the GTE OuterProduct0 operation: takes a matrix row, a vector and an
 * output vector and runs the COP2 outer-product sequence via gte_OuterProduct0_lib.
 */
void OuterProduct0(s32 *matrix, s32 *vector, s32 *out) {
    gte_OuterProduct0_lib(matrix, vector, out);
}
