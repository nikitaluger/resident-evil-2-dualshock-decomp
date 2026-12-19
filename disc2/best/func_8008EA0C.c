/* identical to func_8008EA54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800ADE68[];
typedef struct Matrix { s16 m[3][3]; s32 t[3]; } Matrix;
Matrix *func_8008EA0C(s32 arg0, Matrix *arg1) {
    s32 cos;
    s32 sin;
    Matrix *ret;
    rte_rot_y_head6(arg0, arg1, cos, sin, ret);
    rte_rot_xy_rows2(arg1, cos, sin);
    return ret;
}
