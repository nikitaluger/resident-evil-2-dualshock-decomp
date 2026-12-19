extern s16 D_800AB20A[];
extern s32 D_800C3BE0[];
void RotMatrix(s16 *arg0, s32 *arg1);
void ApplyMatrixSV(s32 *arg0, s32 *arg1, s32 *arg2);

void Rot_vector(s16 dir, s32 *p, s32 *q) {
    register s16 *pVy;
    register s32 *pMat;

    pVy = &D_800AB20A[0];
    *pVy = dir;
    pMat = D_800C3BE0;
    RotMatrix(pVy - 1, pMat);
    ApplyMatrixSV(pMat, p, q);
}
