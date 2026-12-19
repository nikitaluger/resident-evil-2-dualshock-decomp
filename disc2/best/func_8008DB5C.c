/* identical to ApplyMatrixSV in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void *func_8008DB5C(void *m, void *v, void *out) {
    void *r;
    void *res;

    r = out;
    gte_SetRotMatrix_lib(m);
    gte_ldv0(v);
    gte_nop();
    gte_rtv0_b();
    gte_stsv_a2(r);
    gte_move_v0_a2(res, r);
    return res;
}
