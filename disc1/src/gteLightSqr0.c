/**
 * Squares the input vector with the GTE (shift 0) and stores the result to outVec.
 * Returns outVec.
 */
s32 *gteLightSqr0(s32 *inVec, s32 *outVec) {
    s32 *result;

    result = outVec;
    gte_ldlvl(inVec);
    gte_nop();
    gte_sqr0_b();
    gte_stlvnl_a1(result);
    return result;
}

/**
 * Squares the input vector with the GTE (shift 12) and stores the result to outVec.
 * Returns outVec.
 */
s32 *gteLightSqr12(s32 *inVec, s32 *outVec) {
    s32 *result;

    result = outVec;
    gte_ldlvl(inVec);
    gte_nop();
    gte_sqr12_b();
    gte_stlvnl_a1(result);
    return result;
}
