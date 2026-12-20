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
void getBonePosition(struct SVECTOR *outPos, u32 rFlg, u32 kan, u32 seq);
void RotMatrixY(s32 angle, struct MATRIX8 *m);
void ApplyMatrixSV(struct MATRIX8 *m, struct SVECTOR *in, struct SVECTOR *out);

/**
 * Computes a bone position from the given animation data, rotates it by the entity's Y angle,
 * and stores it as the entity's world position offset by the entity's base position.
 */
void setEntityBonePosition(u8 *pEm, u32 kan, u32 seq, u32 rFlg) {
    struct MATRIX8 m;
    struct SVECTOR sv;
    struct SVECTOR *pSv;
    struct MATRIX8 *pM;

    pSv = &sv;
    pM = &m;
    getBonePosition(pSv, rFlg, kan, seq);
    m = *(struct MATRIX8 *)gIdentityMatrix;
    RotMatrixY(*(s16 *)(pEm + 0x76), pM);
    ApplyMatrixSV(pM, pSv, pSv);
    *(s32 *)(pEm + 0x38) = *(s16 *)(pEm + 0x164) + sv.vx;
    *(s32 *)(pEm + 0x3C) = *(s16 *)(pEm + 0x166) + sv.vy;
    *(s32 *)(pEm + 0x40) = *(s16 *)(pEm + 0x168) + sv.vz;
}
