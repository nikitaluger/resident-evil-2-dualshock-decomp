extern s16 gYawAngleScratch[];
extern s32 gRotMatrixOut[];
void RotMatrix(s16 *arg0, s32 *arg1);
void copyMatrixToRotMat(s32 *arg0, s32 *arg1);
void ApplyMatrixSV(s32 *arg0, s32 *arg1, s32 *arg2);

/* Builds a rotation matrix from a yaw angle (writes yaw into the scratch angle, calls RotMatrix), copies srcMat into the output matrix, then applies the matrix to vecIn producing vecOut. Used by turnActorTowardTarget, turnFacingTowardDir, getMatrixAxisYaw and getMatrixAxis. */ void transformVecByYawMatrix(s16 yaw, s32 *srcMat, s32 *vecIn, s32 *vecOut) {
    register s16 *yawPtr;
    register s32 *matOut;

    yawPtr = &gYawAngleScratch[0];
    *yawPtr = yaw;
    matOut = gRotMatrixOut;
    RotMatrix(yawPtr - 1, matOut);
    copyMatrixToRotMat(srcMat, matOut);
    ApplyMatrixSV(matOut, vecIn, vecOut);
}
