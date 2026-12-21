/* identical to func_80077600 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR gTempSvector;
void rotateVectorByDir(s16 arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

/**
 * Computes an enemy's offset position: scales a direction-derived value (value *
 * 0xB3 >> 7), clears z, rotates the vector by the enemy's facing angle, then adds
 * the rotated x/z to the base position at +0x38/+0x40.
 */
void computeEnemyOffsetPosition(u8 *pEm) {
    register struct SVECTOR *pSvec;
    s32 Tmp;

    pSvec = &gTempSvector;
    Tmp = (s32)((u32)*(u16 *)(pEm + 0x90) * 0xB3) >> 7;
    gTempSvector.vz = 0;
    pSvec->vx = Tmp;
    rotateVectorByDir(*(s16 *)(pEm + 0x76), pSvec, pSvec);
    *(s16 *)(pEm + 0x15C) = pSvec->vx + *(s32 *)(pEm + 0x38);
    *(s16 *)(pEm + 0x160) = gTempSvector.vz + *(s32 *)(pEm + 0x40);
}
