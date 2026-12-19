extern s32 SinCosTable[];
typedef struct Matrix { s16 m[3][3]; s32 t[3]; } Matrix;
/**
 * libgte RotMatrixX: looks the angle up in the packed SinCosTable and rewrites rows 1 and 2 of the 3x3
 * rotation matrix (the X-axis rotation leaves row 0 untouched). Returns the matrix pointer.
 */
Matrix *rotMatrixX(s32 angle, Matrix *matrix) {
    s32 cos;
    s32 sin;
    Matrix *pMatrix;
    rte_rot_y_head4(angle, matrix, cos, sin, pMatrix);
    rte_rot_y_rows_t(matrix, cos, sin);
    return pMatrix;
}
