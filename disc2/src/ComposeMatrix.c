/* identical to CompM in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

/* Composes two transform matrices with the GTE */ void ComposeMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2) {
    s32 *tmp;
    s16 *srcCol;
    s16 *dstCol1;
    s16 *dstCol2;

    gte_SetRotMatrix(m0);
    gte_SetTransMatrix(m0);

    gte_ldclmv(&m1->m[0][0]);
    gte_rtir();

    srcCol = &m1->m[0][1];
    dstCol1 = &m2->m[0][1];

    gte_stclmv(&m2->m[0][0]);
    gte_ldclmv(srcCol);
    gte_rtir();

    srcCol = &m1->m[0][2];
    dstCol2 = &m2->m[0][2];

    gte_stclmv(dstCol1);
    gte_ldclmv(srcCol);
    gte_rtir();

    m1 = (MATRIX *)&m1->t[0];

    gte_stclmv(dstCol2);

    gte_ldlv0_c(m1);

    m1 = (MATRIX *)&m2->t[0];

    gte_stlvnl((s32 *)m1);

    tmp = (s32 *)m1;
}
