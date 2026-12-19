extern s16 D_800AB212[];
extern s32 D_800C3C00[];
void RotMatrix(s16 *arg0, s32 *arg1);
void func_8008DA44(s32 *arg0, s32 *arg1);
void ApplyMatrixSV(s32 *arg0, s32 *arg1, s32 *arg2);

void transformVecByYawMatrix(s16 dir, s32 *pM, s32 *p, s32 *q) {
    register s16 *pVy;
    register s32 *pMat;

    pVy = &D_800AB212[0];
    *pVy = dir;
    pMat = D_800C3C00;
    RotMatrix(pVy - 1, pMat);
    func_8008DA44(pM, pMat);
    ApplyMatrixSV(pMat, p, q);
}
