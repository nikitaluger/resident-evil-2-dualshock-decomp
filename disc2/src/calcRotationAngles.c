/* Scratch work: a MATRIX-shaped rotation (5 words) plus a vector, and a full
 * 32-byte MATRIX buffer. */
typedef struct { s32 rot[5]; s32 vec[3]; } MatrixWork;
typedef struct { s32 m[8]; } MatrixBuf;

s32 ratan2(s32, s32);
void func_8008D4F4(void *, void *);
s32 SquareRoot12(s32);
void func_8008D9FC(void *, void *);
void ApplyMatrixSV(void *, u16 *, s32 *);
void transposeMatrix(void *, void *);
void RotMatrix(void *, void *);

/**
 * Composes an extra rotation onto a model matrix and extracts the resulting
 * Euler angles.  The rotation built from addDir is multiplied into pM and pM
 * is renormalized; pDir[0] (pitch) and pDir[1] (yaw) are read from pM's Z axis,
 * then pDir[2] (roll) is measured by transforming pM's X axis through the
 * inverse of that pitch/yaw rotation.  pPos is copied into a scratch vector
 * but does not affect the result.
 */
void calcRotationAngles(s32 *pPos, s16 *pDir, s16 *pM, void *addDir) {
    MatrixWork work;
    MatrixBuf matT;
    u16 axisX[3];
    s32 rotVec[4];
    s16 zx;
    s16 zy;
    s16 zz;
    s32 zNorm;
    s32 cosSq;

    work.vec[0] = pPos[0];
    work.vec[1] = pPos[1];
    work.vec[2] = pPos[2];
    RotMatrix(addDir, work.rot);
    func_8008D9FC(work.rot, pM);
    func_8008D4F4(pM, pM);
    zx = pM[2];
    zy = pM[5];
    zz = pM[8];
    zNorm = zx * zx;
    zNorm += zy * zy;
    zNorm += zz * zz;
    zNorm = (zx << 12) / (zNorm / 0x1000);
    pDir[0] = ratan2(-zy, zz);
    cosSq = zNorm * zNorm;
    if (cosSq < 0) {
        cosSq += 0xFFF;
    }
    pDir[1] = ratan2(zNorm, SquareRoot12(0x1000 - (cosSq >> 12)));
    pDir[2] = 0;
    work.vec[0] = 0;
    work.vec[1] = 0;
    work.vec[2] = 0;
    RotMatrix(pDir, work.rot);
    transposeMatrix(work.rot, matT.m);
    axisX[0] = *(u16 *)((u8 *)pM + 0x0);
    axisX[1] = *(u16 *)((u8 *)pM + 0x6);
    axisX[2] = *(u16 *)((u8 *)pM + 0xC);
    ApplyMatrixSV(matT.m, axisX, rotVec);
    pDir[2] = ratan2(rotVec[1], rotVec[0]);
}
