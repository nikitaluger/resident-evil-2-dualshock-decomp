/**
 * Loads a 3x3 rotation matrix into the GTE's rotation control registers ($0-$4). Thin function wrapper
 * around the Psy-Q inline helper gte_SetRotMatrix_lib so callers can invoke it as an ordinary
 * function.
 */
void GteSetRotMatrixWrapper(s32 *matrix) {
    gte_SetRotMatrix_lib(matrix);
}
