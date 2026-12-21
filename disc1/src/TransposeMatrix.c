/* 3x3 s16 matrix in the GTE-friendly packed form: 9 halfwords, the last one
 * (m22) stored after the four words. The halfword view is column-major, so
 * h[col*3 + row] is element m(row,col); transposing swaps h1<->h3, h2<->h6
 * and h5<->h7. */
typedef union {
    s32 w[4];
    s16 h[8];
    struct {
        s16 m00, m10, m20, m01, m11, m21, m02, m12;
    } e;
} M;
typedef struct {
    M m;
    s16 m22;
} T;

/**
 * Transposes a 3x3 s16 matrix: copies src into dst with rows and columns
 * swapped. The four overlapping word copies each transpose two halfwords at
 * once and the following halfword stores patch the elements they got wrong;
 * the register-pinned locals reproduce the original Psy-Q allocation.
 * Returns dst.
 */
T *TransposeMatrix(T *src, T *dst) {
    gte_trans_decl_t1(t1);
    gte_trans_decl_t2(t2);
    gte_trans_decl_t3(t3);
    gte_trans_decl_a1(T, out);
    gte_trans_decl_v0(T, ret);
    out = dst;
    gte_trans_move_v0_a1(ret, out);
    t1 = src->m.w[0];
    t2 = src->m.w[1];
    out->m.w[1] = t1;
    out->m.w[0] = t2;
    out->m.e.m00 = t1;
    t3 = src->m.w[2];
    t1 = src->m.w[3];
    out->m.w[3] = t3;
    out->m.w[2] = t1;
    out->m.e.m02 = t2;
    out->m.e.m11 = t3;
    t2 = src->m22;
    out->m.e.m20 = t1;
    out->m22 = t2;
    return ret;
}
