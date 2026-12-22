/* identical to func_80077384 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gRotDirY[];
extern s32 sRotMatrix[];
void RotMatrix(s16 *arg0, s32 *arg1);
void ApplyMatrix(s32 *arg0, s32 *arg1, s32 *arg2);

/**
 * Rotates the vector pSrc around the Y axis by dir and stores the result in pDst. It writes the angle
 * into the shared direction scratch, builds a rotation matrix with RotMatrix and applies it with
 * ApplyMatrix.
 */
void rotateVectorByDir(s16 dir, s32 *pSrc, s32 *pDst) {
    register s16 *pVy;
    register s32 *pMat;

    pVy = &gRotDirY[0];
    *pVy = dir;
    pMat = sRotMatrix;
    RotMatrix(pVy - 1, pMat);
    ApplyMatrix(pMat, pSrc, pDst);
}
