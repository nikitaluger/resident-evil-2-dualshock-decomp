typedef union { s32 w[4]; s16 h[8]; } M;
typedef struct { M m; s16 extra; } T;
T *transposeMatrix(T *src, T *dst) {
    gte_trans_decl_t1(a);
    gte_trans_decl_t2(b);
    gte_trans_decl_t3(c);
    gte_trans_decl_a1(T, base);
    gte_trans_decl_v0(T, ret);
    base = dst;
    gte_trans_move_v0_a1(ret, base);
    a = src->m.w[0];
    b = src->m.w[1];
    base->m.w[1] = a;
    base->m.w[0] = b;
    base->m.h[0] = a;
    c = src->m.w[2];
    a = src->m.w[3];
    base->m.w[3] = c;
    base->m.w[2] = a;
    base->m.h[6] = b;
    base->m.h[4] = c;
    b = src->extra;
    base->m.h[2] = a;
    base->extra = b;
    return ret;
}
