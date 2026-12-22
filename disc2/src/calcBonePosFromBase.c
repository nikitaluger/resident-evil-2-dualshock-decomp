/* identical to calcBonePosFromBase in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct MATRIX8 {
    s32 w[8];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *gCurrentActor;
extern s32 gIdentityMatrix[];
void getBoneLocalOffset(struct SVECTOR *arg0, u32 arg1, u32 arg2, u32 arg3);
void RotMatrixY(s32 arg0, struct MATRIX8 *arg1);
void ApplyMatrix(struct MATRIX8 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

/**
 * Derives the current actor's animated bone position (0x164) from its world position (0x38) by
 * rotating the frame vector selected by Kan/Seq/R_flg by the actor's facing angle, then mirrors it
 * into pEnemy. The inverse of calcBasePosFromBone.
 */
void calcBonePosFromBase(u8 *pEnemy, u32 Kan, u32 Seq, u32 R_flg) {
    struct MATRIX8 matrix;
    struct SVECTOR boneVec;
    struct SVECTOR *pBoneVec;
    struct MATRIX8 *pMatrix;
    u8 *pActor;

    pActor = gCurrentActor;
    pBoneVec = &boneVec;
    pMatrix = &matrix;
    getBoneLocalOffset(pBoneVec, R_flg, Kan, Seq);
    matrix = *(struct MATRIX8 *)gIdentityMatrix;
    RotMatrixY(*(s16 *)(pActor + 0x76), pMatrix);
    ApplyMatrix(pMatrix, pBoneVec, pBoneVec);
    *(s16 *)(pActor + 0x164) = *(s32 *)(pActor + 0x38) - pBoneVec->vx;
    *(s16 *)(pActor + 0x166) = *(s32 *)(pActor + 0x3C) - pBoneVec->vy;
    *(s16 *)(pActor + 0x168) = *(s32 *)(pActor + 0x40) - pBoneVec->vz;
    *(s16 *)(pEnemy + 0x164) = *(s16 *)(pActor + 0x164);
    *(s16 *)(pEnemy + 0x166) = *(s16 *)(pActor + 0x166);
    *(s16 *)(pEnemy + 0x168) = *(s16 *)(pActor + 0x168);
}
