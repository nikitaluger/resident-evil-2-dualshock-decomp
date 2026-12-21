/* identical to calcEnemyPartWorldPos in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct MATRIX8 {
    s32 w[8];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern s32 gIdentityMatrix[];
void getBoneLocalOffset(struct SVECTOR *pOffset, u32 reverseFlag, u32 Kan, u32 Seq);
void RotMatrixY(s32 arg0, struct MATRIX8 *arg1);
void ApplyMatrix(struct MATRIX8 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

/**
 * Computes the world-space position of an enemy body part: reads the bone's
 * local offset from the animation data, rotates it by the enemy's heading and
 * stores it, added to the part's base offset, at EnemyWork + 0x38..0x40.
 */
void calcEnemyPartWorldPos(u8 *pEm, u32 Kan, u32 Seq, u32 reverseFlag) {
    struct MATRIX8 rotMatrix;
    struct SVECTOR offset;
    struct SVECTOR *pOffset;
    struct MATRIX8 *pRotMatrix;

    pOffset = &offset;
    pRotMatrix = &rotMatrix;
    getBoneLocalOffset(pOffset, reverseFlag, Kan, Seq);
    rotMatrix = *(struct MATRIX8 *)gIdentityMatrix;
    RotMatrixY(*(s16 *)(pEm + 0x76), pRotMatrix);
    ApplyMatrix(pRotMatrix, pOffset, pOffset);
    *(s32 *)(pEm + 0x38) = *(s16 *)(pEm + 0x164) + offset.vx;
    *(s32 *)(pEm + 0x3C) = *(s16 *)(pEm + 0x166) + offset.vy;
    *(s32 *)(pEm + 0x40) = *(s16 *)(pEm + 0x168) + offset.vz;
}
