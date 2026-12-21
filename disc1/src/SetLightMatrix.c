/**
 * PsyQ libgte SetLightMatrix: loads the 3x3 light matrix at pMatrix (words at +0 through +0x10) into
 * GTE control registers $8-$12 with ctc2, in the standalone library form that loads all words before
 * writing them.
 */
void SetLightMatrix(s32 *pMatrix) {
    gte_SetLightMatrix_lib(pMatrix);
}
