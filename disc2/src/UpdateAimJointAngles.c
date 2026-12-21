/* identical to UpdateAimJointAngles in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { s32 w[8]; } Mat18728;
typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } Sv18728;
typedef struct { s32 vx; s32 vy; s32 vz; s32 pad; } Vec18728;
extern s32 *gPartsTable[];
extern s32 gIdentityMatrix[];
void buildRotationMatrix(void *arg0, void *arg1);
void RotMatrixY(s32 arg0, void *arg1);
void RotMatrixZ(s32 arg0, void *arg1);
void ApplyMatrixSV(void *arg0, void *arg1, void *arg2);
void ComposeMatrix(s32 *arg0, s32 *arg1, s32 *arg2);
void calcRelativeMatrix(void *arg0, void *arg1, void *arg2);
s16 calcAimTiltAngle(s16 arg0, s16 arg1);
s16 calcAimPitchAngle(s16 arg0, s16 arg1);
s32 sinQ12(s32 arg0);

/**
 * Computes and damps aim joint rotation angles from target/world position deltas, then rebuilds the
 * joint rotation matrix.
 */
void UpdateAimJointAngles(void *arg0, s32 *arg1, u16 arg2, s32 arg3, s16 arg4, s32 arg5, s16 arg6, u16 arg7, s32 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12) {
    Mat18728 mat10;
    Sv18728 sv;
    Vec18728 vec1;
    Vec18728 vec2;
    Vec18728 vec3;
    Mat18728 mat68;
    Mat18728 mat88;
    s32 *pGlobal;
    s32 *pMat48;
    s32 *pMat68;
    s32 *pVec3;
    s16 res1;
    s16 res2;
    s32 *pOut;
    s32 restore_y;
    s32 restore_z;

    pMat48 = (s32 *)((u8 *)arg0 + 0x48);
    *(s32 *)&sv.vx = (u16)(*(u16 *)((u8 *)arg0 + 0x68) + *(u16 *)((u8 *)arg0 + 0x9A));
    sv.vz = *(u16 *)((u8 *)arg0 + 0x6C) + *(u16 *)((u8 *)arg0 + 0x98);
    buildRotationMatrix(&sv, &mat10);
    RotMatrixY(*(s16 *)((u8 *)arg0 + 0x6A), &mat10);
    *(s32 *)&sv.vx = arg2 << 16;
    sv.vz = 0;
    gte_SetRotMatrix(mat10.w);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl((s32 *)&vec1);
    sv.vy = arg7;
    gte_ldv0(&sv);
    gte_rtv0();
    vec1.vx += *(s32 *)((u8 *)arg0 + 0x5C);
    vec1.vy += *(s32 *)((u8 *)arg0 + 0x60) + (s16)arg3;
    vec1.vz += *(s32 *)((u8 *)arg0 + 0x64);
    gte_stlvnl((s32 *)&vec2);
    pGlobal = gPartsTable[0];
    pMat68 = mat68.w;
    ComposeMatrix((s32 *)((u8 *)&gPartsTable - 0x174), (s32 *)((u8 *)pGlobal + 0x18), pMat68);
    ComposeMatrix(pMat68, (s32 *)((u8 *)pGlobal + 0x578), (s32 *)((u8 *)pGlobal + 0x5A8));
    pGlobal = (s32 *)((u8 *)pGlobal + 0x5A8);
    mat68 = *(Mat18728 *)gIdentityMatrix;
    mat68.w[5] = vec1.vx;
    mat68.w[6] = vec1.vy;
    mat68.w[7] = vec1.vz;
    calcRelativeMatrix(pGlobal, pMat68, mat88.w);
    vec2.vx += *(s32 *)((u8 *)arg0 + 0x5C);
    vec2.vy += *(s32 *)((u8 *)arg0 + 0x60) + (s16)arg8;
    vec2.vz += *(s32 *)((u8 *)arg0 + 0x64);
    {
        s32 f2c;
        s32 f30;
        s32 f34;
        f2c = *(u16 *)((u8 *)arg0 + 0x2C);
        f30 = *(u16 *)((u8 *)arg0 + 0x30);
        f34 = *(s32 *)((u8 *)arg0 + 0x34);
        *(s32 *)&sv.vx = (f2c << 4) | (f30 << 20);
        sv.vz = f34 << 4;
    }
    pVec3 = (s32 *)&vec3;
    ApplyMatrixSV(arg1, &sv, pVec3);
    *(s32 *)((u8 *)arg0 + 0x5C) = (vec3.vx >> 4) + arg1[5];
    *(s32 *)((u8 *)arg0 + 0x60) = (vec3.vy >> 4) + arg1[6];
    *(s32 *)((u8 *)arg0 + 0x64) = (vec3.vz >> 4) + arg1[7];
    mat10 = *(Mat18728 *)gIdentityMatrix;
    RotMatrixY(-*(s16 *)((u8 *)arg0 + 0x6A), &mat10);
    *(s32 *)&sv.vx = ((*(s32 *)((u8 *)arg0 + 0x60) - vec1.vy) << 18) | (((*(s32 *)((u8 *)arg0 + 0x5C) - vec1.vx) & 0xFFFF) << 2);
    sv.vz = (*(s32 *)((u8 *)arg0 + 0x64) - vec1.vz) << 2;
    ApplyMatrixSV(&mat10, &sv, pVec3);
    res1 = calcAimTiltAngle(vec3.vx, vec3.vy);
    *(s32 *)&sv.vx = ((*(s32 *)((u8 *)arg0 + 0x60) - vec2.vy) << 18) | (((*(s32 *)((u8 *)arg0 + 0x5C) - vec2.vx) & 0xFFFF) << 2);
    sv.vz = (*(s32 *)((u8 *)arg0 + 0x64) - vec2.vz) << 2;
    RotMatrixZ(-(*(s16 *)((u8 *)arg0 + 0x6C) + *(s16 *)((u8 *)arg0 + 0x98)), &mat10);
    ApplyMatrixSV(&mat10, &sv, pVec3);
    res2 = calcAimPitchAngle(-vec3.vz, vec3.vy);
    restore_y = ((s16)arg4 * sinQ12((s16)res1 - (s16)arg6)) >> 12;
    *(s16 *)((u8 *)arg0 + 0x98) -= *(s16 *)((u8 *)arg0 + 0x98) / (s16)arg5;
    *(s16 *)((u8 *)arg0 + 0x98) = (*(s16 *)((u8 *)arg0 + 0x98) - restore_y) & 0xFFF;
    if ((*(s16 *)((u8 *)arg0 + 0x98) & 0x800) != 0) {
        *(s16 *)((u8 *)arg0 + 0x98) -= 0x1000;
    }
    restore_z = ((s16)arg9 * sinQ12((s16)res2 - (s16)arg11)) >> 12;
    *(s16 *)((u8 *)arg0 + 0x9A) -= *(s16 *)((u8 *)arg0 + 0x9A) / (s16)arg10;
    *(s16 *)((u8 *)arg0 + 0x9A) = (*(s16 *)((u8 *)arg0 + 0x9A) - restore_z) & 0xFFF;
    if ((*(s16 *)((u8 *)arg0 + 0x9A) & 0x800) != 0) {
        *(s16 *)((u8 *)arg0 + 0x9A) -= 0x1000;
    }
    *(s16 *)((u8 *)arg0 + 0x6C) = res1;
    *(s32 *)((u8 *)arg0 + 0x68) = (u16)res2;
    buildRotationMatrix((u8 *)arg0 + 0x68, pMat48);
    *(s16 *)((u8 *)arg0 + 0x6A) = arg12;
    RotMatrixY((s16)arg12, pMat48);
}
