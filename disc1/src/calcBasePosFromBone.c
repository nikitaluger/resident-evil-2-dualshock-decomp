struct MATRIX8 {
    s32 w[8];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *gPlayerEm;
extern s32 gIdentityMatrix[];
void getBonePosition(struct SVECTOR *arg0, u32 arg1, u32 arg2, u32 arg3);
void RotMatrixY(s32 arg0, struct MATRIX8 *arg1);
void ApplyMatrixSV(struct MATRIX8 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

/**
 * Computes the player model's base position: reads the current bone offset from the model and
 * animation, rotates it by the player's heading, subtracts it from the player's position, and stores
 * the result in both the player and the given entity.
 */
void calcBasePosFromBone(u8 *pEm, u32 pKan, u32 pSeq, u32 reverseFlag) {
    struct MATRIX8 rotMatrix;
    struct SVECTOR boneVec;
    struct SVECTOR *pBoneVec;
    struct MATRIX8 *pRotMatrix;
    u8 *pPlayer;

    pPlayer = gPlayerEm;
    pBoneVec = &boneVec;
    pRotMatrix = &rotMatrix;
    getBonePosition(pBoneVec, reverseFlag, pKan, pSeq);
    rotMatrix = *(struct MATRIX8 *)gIdentityMatrix;
    RotMatrixY(*(s16 *)(pPlayer + 0x76), pRotMatrix);
    ApplyMatrixSV(pRotMatrix, pBoneVec, pBoneVec);
    *(s16 *)(pPlayer + 0x164) = *(s32 *)(pPlayer + 0x38) - pBoneVec->vx;
    *(s16 *)(pPlayer + 0x166) = *(s32 *)(pPlayer + 0x3C) - pBoneVec->vy;
    *(s16 *)(pPlayer + 0x168) = *(s32 *)(pPlayer + 0x40) - pBoneVec->vz;
    *(s16 *)(pEm + 0x164) = *(s16 *)(pPlayer + 0x164);
    *(s16 *)(pEm + 0x166) = *(s16 *)(pPlayer + 0x166);
    *(s16 *)(pEm + 0x168) = *(s16 *)(pPlayer + 0x168);
}
