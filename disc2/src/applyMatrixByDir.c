/* identical to func_800773EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800AB1CE[];
extern s32 D_800C3BB8[];
void RotMatrix(s16 *arg0, s32 *arg1);
void func_8008D9FC(s32 *arg0, s32 *arg1);
void ApplyMatrix(s32 *arg0, s32 *arg1, s32 *arg2);

void applyMatrixByDir(s16 dir, s32 *pM, s32 *p, s32 *q) {
    register s16 *pVy;
    register s32 *pMat;

    pVy = &D_800AB1CE[0];
    *pVy = dir;
    pMat = D_800C3BB8;
    RotMatrix(pVy - 1, pMat);
    func_8008D9FC(pM, pMat);
    ApplyMatrix(pMat, p, q);
}
