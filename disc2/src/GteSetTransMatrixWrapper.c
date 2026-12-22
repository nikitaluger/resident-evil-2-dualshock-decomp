/**
 * Loads the translation vector from a matrix into the GTE translation registers.
 */
void GteSetTransMatrixWrapper(s32 *matrix) { gte_SetTransMatrix_lib(matrix); }
