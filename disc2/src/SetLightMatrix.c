/**
 * Loads a light source matrix into the GTE's light control registers ($8-$12). Thin function wrapper
 * around the Psy-Q inline helper gte_SetLightMatrix_lib so callers can invoke it as an ordinary
 * function.
 */
void SetLightMatrix(s32 *matrix) {
    gte_SetLightMatrix_lib(matrix);
}
