/* identical to func_8008E714 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_sinCosTable[];
typedef struct Matrix { s16 m[3][3]; s32 t[3]; } Matrix;
/**
 * Fills the 3x3 rotation part of matrix with the Y-axis rotation for the given 12-bit angle, taking
 * cos/sin from g_sinCosTable (4096 fixed point), and returns the same matrix pointer.
 */
Matrix *buildRotationMatrixY(s32 angle, Matrix *matrix) {
    s32 cos;
    s32 sin;
    Matrix *ret;
    rte_rot_y_head4(angle, matrix, cos, sin, ret);
    rte_rot_y_rows_t(matrix, cos, sin);
    return ret;
}
