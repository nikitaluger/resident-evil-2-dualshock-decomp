/* identical to CompM in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

void func_8002CEB0(MATRIX *m0, MATRIX *m1, MATRIX *m2) {
    s32 *v;
    s16 *src;
    s16 *dst1;
    s16 *dst2;

    gte_SetRotMatrix(m0);
    gte_SetTransMatrix(m0);

    gte_ldclmv(&m1->m[0][0]);
    gte_rtir();

    src = &m1->m[0][1];
    dst1 = &m2->m[0][1];

    gte_stclmv(&m2->m[0][0]);
    gte_ldclmv(src);
    gte_rtir();

    src = &m1->m[0][2];
    dst2 = &m2->m[0][2];

    gte_stclmv(dst1);
    gte_ldclmv(src);
    gte_rtir();

    m1 = (MATRIX *)&m1->t[0];

    gte_stclmv(dst2);

    gte_ldlv0_c(m1);

    m1 = (MATRIX *)&m2->t[0];

    gte_stlvnl((s32 *)m1);

    v = (s32 *)m1;
}
