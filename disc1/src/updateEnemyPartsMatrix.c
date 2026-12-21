void RotMatrix(s32, s32 *);
void ScaleMatrix(s32 *, s32 *);
void transformEnemyPartMatrix(s32 *, s32 *, s32, s32 *);

/**
 * Rebuilds an enemy's drawing matrix from its rotation at +0x74 (uniformly scaled when flag 0x800 is
 * set), then walks the part list at +0x198 and transforms each of the Parts_num parts in turn.
 */
void updateEnemyPartsMatrix(u8 *pWork) {
    s32 scale[3];
    u8 partCount;
    s32 *pPart;

    pPart = *(s32 **)(pWork + 0x198);
    RotMatrix((s32)(pWork + 0x74), (s32 *)(pWork + 0x24));
    if (*(s32 *)pWork & 0x800) {
        scale[0] = *(s16 *)(pWork + 0x176);
        scale[1] = *(s16 *)(pWork + 0x176);
        scale[2] = *(s16 *)(pWork + 0x176);
        ScaleMatrix((s32 *)(pWork + 0x24), scale);
    }
    partCount = *(u8 *)(pWork + 0x107);
    do {
        transformEnemyPartMatrix((s32 *)pWork, pPart, *pPart, pPart + 0x12);
        pPart += 0x2B;
    } while (--partCount);
}
