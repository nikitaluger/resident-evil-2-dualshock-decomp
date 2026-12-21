/**
 * Loads a color matrix into the GTE control registers (C2_C16-C2_C20) for lighting color calculations.
 */
void SetColorMatrix(s32 *m) {
    gte_SetColorMatrix_lib(m);
}
