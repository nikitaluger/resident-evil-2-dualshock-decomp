/**
 * PsyQ libgte SetRotMatrix: loads the 3x3 rotation matrix at pMatrix (words at +0, +4, +8, +0xC,
 * +0x10) into GTE control registers $0-$4 with ctc2. This is the standalone library body, which loads
 * every word before the ctc2 writes.
 */
void SetRotMatrix(s32 *pMatrix) {
    gte_SetRotMatrix_lib(pMatrix);
}
