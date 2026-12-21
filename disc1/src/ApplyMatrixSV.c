/* Applies the rotation+scaling part of matrix (no translation) to the 3D vector vec via GTE mvmva 1 (SV transform), storing x/y/z into result and returning result. Used by the actor move-by-matrix and bone-position helpers. */ void *ApplyMatrixSV(void *matrix, void *vec, void *result) {
    void *ret;
    void *retCopy;

    ret = result;
    gte_SetRotMatrix_lib(matrix);
    gte_ldv0(vec);
    gte_nop();
    gte_rtv0_b();
    gte_stsv_a2(ret);
    gte_move_v0_a2(retCopy, ret);
    return retCopy;
}
