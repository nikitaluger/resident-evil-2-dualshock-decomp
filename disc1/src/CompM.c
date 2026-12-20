typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

/*
 * Composes two GTE matrices: m2 = m0 * m1. The rotation of m0 is loaded into the
 * GTE and multiplied by each column of m1's rotation, then m1's translation is
 * transformed by m0 and stored as m2's translation.
 */
void CompM(MATRIX *m0, MATRIX *m1, MATRIX *m2) {
    s16 *colSrc;
    s16 *colDst1;
    s16 *colDst2;

    gte_SetRotMatrix(m0);
    gte_SetTransMatrix(m0);

    gte_ldclmv(&m1->m[0][0]);
    gte_rtir();

    colSrc = &m1->m[0][1];
    colDst1 = &m2->m[0][1];

    gte_stclmv(&m2->m[0][0]);
    gte_ldclmv(colSrc);
    gte_rtir();

    colSrc = &m1->m[0][2];
    colDst2 = &m2->m[0][2];

    gte_stclmv(colDst1);
    gte_ldclmv(colSrc);
    gte_rtir();

    m1 = (MATRIX *)&m1->t[0];

    gte_stclmv(colDst2);

    gte_ldlv0_c(m1);

    m1 = (MATRIX *)&m2->t[0];

    gte_stlvnl((s32 *)m1);
}
