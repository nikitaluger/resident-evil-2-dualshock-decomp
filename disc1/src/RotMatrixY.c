extern s32 SinCosTable[];
typedef struct Matrix { s16 m[3][3]; s32 t[3]; } Matrix;
/**
 * Rotates a 3x3 fixed-point matrix around the Y axis: looks sin/cos of the angle up in SinCosTable and
 * rewrites the nine matrix entries in place using the fixed-point multiply/shift sequence. Returns the
 * matrix pointer.
 */
Matrix *RotMatrixY(s32 angle, Matrix *matrix) {
    s32 cos;
    s32 sin;
    Matrix *result;
    rte_rot_y_head5(angle, matrix, cos, sin, result);
    rte_rot_y_rows2(matrix, cos, sin);
    return result;
}
