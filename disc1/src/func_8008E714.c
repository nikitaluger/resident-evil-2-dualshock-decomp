extern s32 D_800ADEAC[];
typedef struct Matrix { s16 m[3][3]; s32 t[3]; } Matrix;
Matrix *func_8008E714(s32 arg0, Matrix *arg1) {
    s32 cos;
    s32 sin;
    Matrix *ret;
    rte_rot_y_head4(arg0, arg1, cos, sin, ret);
    rte_rot_y_rows_t(arg1, cos, sin);
    return ret;
}
