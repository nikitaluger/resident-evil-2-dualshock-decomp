typedef union {
    s32 w[4];
    s16 h[8];
} MatrixWords16;

typedef struct {
    MatrixWords16 m;  /* 0x00: first 8 elements of the 3x3 matrix */
    s16 extra;        /* 0x10: ninth element */
} Matrix3x3S16;

/**
 * Transposes a 3x3 matrix of s16 elements: the nine halfwords of src are copied
 * into dst with rows and columns swapped (dst[i*3+j] = src[j*3+i]).  It copies
 * pairs of elements as 32-bit words for speed.  Returns dst.
 */
Matrix3x3S16 *transposeMatrix(Matrix3x3S16 *src, Matrix3x3S16 *dst) {
    gte_trans_decl_t1(a);
    gte_trans_decl_t2(b);
    gte_trans_decl_t3(c);
    gte_trans_decl_a1(Matrix3x3S16, out);
    gte_trans_decl_v0(Matrix3x3S16, ret);
    out = dst;
    gte_trans_move_v0_a1(ret, out);
    a = src->m.w[0];
    b = src->m.w[1];
    out->m.w[1] = a;
    out->m.w[0] = b;
    out->m.h[0] = a;
    c = src->m.w[2];
    a = src->m.w[3];
    out->m.w[3] = c;
    out->m.w[2] = a;
    out->m.h[6] = b;
    out->m.h[4] = c;
    b = src->extra;
    out->m.h[2] = a;
    out->extra = b;
    return ret;
}
