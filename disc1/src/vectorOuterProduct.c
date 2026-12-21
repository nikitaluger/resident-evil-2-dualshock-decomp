/**
 * Thin libgte wrapper around the GTE OuterProduct12 operation: takes a matrix row, a vector and an
 * output vector and runs the COP2 outer-product sequence via gte_OuterProduct12_lib.
 */
void vectorOuterProduct(s32 *matrix, s32 *vector, s32 *out) {
    gte_OuterProduct12_lib(matrix, vector, out);
}
