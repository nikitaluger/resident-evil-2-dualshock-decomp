typedef struct { s32 m[5]; s32 v[3]; } S10;
typedef struct { s32 v[8]; } S30;

s32 ratan2(s32, s32);
void func_8008D53C(void *, void *);
s32 func_8008D624(s32);
void copyMatrixToRotMat(void *, void *);
void ApplyMatrix(void *, u16 *, s32 *);
void TransposeMatrix(void *, void *);
void RotMatrix(void *, void *);

/** Computes three rotation angles (outAngles) from a source position/matrix and
 * a target matrix: builds a work matrix from srcMat and srcPos, combines it
 * with targetMat, extracts two angles from targetMat's Z column, then rebuilds
 * a rotation from those angles and takes the final angle from the transformed
 * X axis. Called by updateObjectModelFall. */
void calcRotationAngles(s32 *srcPos, s16 *outAngles, s16 *targetMat, void *srcMat) {
    S10 workMat;
    S30 transposedMat;
    u16 axisVec[3];
    s32 rotatedVec[4];
    s16 m02;
    s16 m12;
    s16 m22;
    s32 scale;
    s32 scaleSq;

    workMat.v[0] = srcPos[0];
    workMat.v[1] = srcPos[1];
    workMat.v[2] = srcPos[2];
    RotMatrix(srcMat, workMat.m);
    copyMatrixToRotMat(workMat.m, targetMat);
    func_8008D53C(targetMat, targetMat);
    m02 = targetMat[2];
    m12 = targetMat[5];
    m22 = targetMat[8];
    scale = m02 * m02;
    scale += m12 * m12;
    scale += m22 * m22;
    scale = (m02 << 12) / (scale / 0x1000);
    outAngles[0] = ratan2(-m12, m22);
    scaleSq = scale * scale;
    if (scaleSq < 0) {
        scaleSq += 0xFFF;
    }
    outAngles[1] = ratan2(scale, func_8008D624(0x1000 - (scaleSq >> 12)));
    outAngles[2] = 0;
    workMat.v[0] = 0;
    workMat.v[1] = 0;
    workMat.v[2] = 0;
    RotMatrix(outAngles, workMat.m);
    TransposeMatrix(workMat.m, transposedMat.v);
    axisVec[0] = *(u16 *)((u8 *)targetMat + 0x0);
    axisVec[1] = *(u16 *)((u8 *)targetMat + 0x6);
    axisVec[2] = *(u16 *)((u8 *)targetMat + 0xC);
    ApplyMatrix(transposedMat.v, axisVec, rotatedVec);
    outAngles[2] = ratan2(rotatedVec[1], rotatedVec[0]);
}
