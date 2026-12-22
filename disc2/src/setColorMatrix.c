/**
 * Loads a 3x3 colour matrix into the GTE's colour control registers ($16-$20). Thin function wrapper
 * around the Psy-Q inline helper gte_SetColorMatrix_lib so callers can invoke it as an ordinary
 * function.
 */
void setColorMatrix(s32 *matrix) {
    gte_SetColorMatrix_lib(matrix);
}
