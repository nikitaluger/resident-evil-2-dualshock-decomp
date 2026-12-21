extern s32 g_sinCosTable[];
typedef struct Matrix { s16 m[3][3]; s32 t[3]; } Matrix;
/**
 * Fills the 3x3 part of matrix with the Z-axis rotation for the given 12-bit angle, taking cos/sin
 * from g_sinCosTable (4096 fixed point), and returns the same matrix pointer.
 */
Matrix *RotMatrixZ(s32 angle, Matrix *matrix) {
    s32 cos;
    s32 sin;
    Matrix *ret;
    rte_rot_y_head6(angle, matrix, cos, sin, ret);
    rte_rot_xy_rows2(matrix, cos, sin);
    return ret;
}
