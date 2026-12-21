void TransposeMatrix(void *, void *);
void MulMatrix0(void *, void *, void *);
void func_8008D7D4(void *, s32 *, s32 *);

/**
 * Builds the transform of pTarget relative to pBase in pResult: transposes pBase's rotation and
 * multiplies it by pTarget, then rotates the position difference (pTarget - pBase) by that transposed
 * rotation and stores it as pResult's translation.
 */
void makeRelativeMatrix(void *pBase, void *pTarget, void *pResult) {
    s32 rotT[8];
    s32 delta[3];

    TransposeMatrix(pBase, rotT);
    MulMatrix0(rotT, pTarget, pResult);
    delta[0] = ((s32 *)pTarget)[5] - ((s32 *)pBase)[5];
    delta[1] = ((s32 *)pTarget)[6] - ((s32 *)pBase)[6];
    delta[2] = ((s32 *)pTarget)[7] - ((s32 *)pBase)[7];
    func_8008D7D4(rotT, delta, delta);
    ((s32 *)pResult)[5] = delta[0];
    ((s32 *)pResult)[6] = delta[1];
    ((s32 *)pResult)[7] = delta[2];
}
