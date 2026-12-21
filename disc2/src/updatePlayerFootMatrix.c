typedef struct {
    s32 w[8];   /* GTE matrix words: rotation in 0..4, translation X/Y/Z in 5..7 */
} Matrix8;

typedef struct {
    u8 pad0[0x18];
    s32 local[8];  /* 0x18: part matrix relative to its parent */
    u8 pad1[0x10];
    s32 world[8];  /* 0x48: composed world matrix of the part */
    u8 pad2[0x44];
} PlayerPart;

void ComposeMatrix(s32 *m0, s32 *m1, s32 *out);
u32 isqrt(s32 arg0);
void RotMatrix(u8 *angles, s32 *matrix);

/** Rebuilds one foot's world matrix by concatenating the player pose with that
 * foot's chain of three leg parts, then either corrects the player position by
 * the difference between the new and the stored foot matrix (mode 0) or stores
 * the horizontal distance between them as a s16 (mode 1, used by turn-align). */
void updatePlayerFootMatrix(u8 *pPlayer, u32 mode, u32 footNo) {
    PlayerPart *pPart;
    Matrix8 footMat;
    s32 dx;
    s32 dz;

    pPart = (PlayerPart *)*(s32 *)(pPlayer + 0x198);
    RotMatrix(pPlayer + 0x74, (s32 *)(pPlayer + 0x24));
    ComposeMatrix((s32 *)(pPlayer + 0x24), pPart->local, footMat.w);
    ComposeMatrix(footMat.w, pPart[1].local, footMat.w);
    pPart += footNo * 3 + 4;
    ComposeMatrix(footMat.w, pPart[-2].local, footMat.w);
    ComposeMatrix(footMat.w, pPart[-1].local, footMat.w);
    ComposeMatrix(footMat.w, pPart->local, footMat.w);
    if (mode == 0) {
        *(s32 *)(pPlayer + 0x38) = *(s32 *)(pPlayer + 0x38) - (footMat.w[5] - pPart->world[5]);
        *(s32 *)(pPlayer + 0x40) = *(s32 *)(pPlayer + 0x40) - (footMat.w[7] - pPart->world[7]);
    } else {
        dx = footMat.w[5] - pPart->world[5];
        dz = footMat.w[7] - pPart->world[7];
        *(s16 *)(pPlayer + 0x144) = isqrt(dx * dx + dz * dz);
    }
}
