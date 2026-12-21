s32 moveModelTextures(void *);
s32 updateEnemyTextureAnimation(void *);

/**
 * Per-frame model update for an actor: when the part flag 0x800 is set it swaps a pair of matrix
 * blocks in the parts work area, clears the flag and resets the related state words, then applies the
 * model's GT3/GT4 texture moves and enemy texture animation.
 */
void updateModelMatrix(void *pEm) {
    u8 *p = (u8 *)pEm;
    u8 *pParts;
    s32 a, b, c, d, t;
    u16 partFlags;

    partFlags = *(u16 *)(p + 0x10E);
    if (partFlags & 0x800) {
        pParts = *(u8 **)(p + 0x198);
        *(u16 *)(p + 0x10E) = partFlags & 0xF7FF;
        a = *(s32 *)(pParts + 0xA1C);
        b = *(s32 *)(pParts + 0xA24);
        c = *(s32 *)(pParts + 0xA20);
        d = *(s32 *)(pParts + 0xA28);
        t = *(s32 *)(pParts + 0x76C);
        *(s32 *)(pParts + 0xA1C) = t;
        t = *(s32 *)(pParts + 0x774);
        *(s32 *)(pParts + 0xA24) = t;
        t = *(s32 *)(pParts + 0x770);
        *(s32 *)(pParts + 0xA20) = t;
        t = *(s32 *)(pParts + 0x778);
        *(s32 *)(pParts + 0x764) = 1;
        *(s32 *)(pParts + 0xA14) = 0;
        *(s32 *)(pParts + 0x76C) = a;
        *(s32 *)(pParts + 0x774) = b;
        *(s32 *)(pParts + 0x770) = c;
        *(s32 *)(pParts + 0x778) = d;
        *(s32 *)(pParts + 0xA28) = t;
    }
    moveModelTextures(pEm);
    updateEnemyTextureAnimation(pEm);
}
