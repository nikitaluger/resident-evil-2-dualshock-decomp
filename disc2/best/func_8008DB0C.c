/* identical to func_8008DB54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void *func_8008DB0C(void *m, void *v, void *out) {
    void *r;
    gte_SetRotMatrix_lib(m);
    gte_ldv0(v);
    gte_nop();
    gte_rtv0_b();
    gte_stlvnl(out);
    gte_move_v0_a2(r, out);
    return r;
}
