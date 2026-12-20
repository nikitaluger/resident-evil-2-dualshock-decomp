/* Foot placement for the player: composes the player's rotation with the
 * leg-part chain to get the foot's world matrix, then either shifts the
 * player's X/Z position by the foot offset (mode 0) or refreshes the stored
 * foot distance used by the walking IK (other modes). */

typedef struct {
    s32 m[8];  /* matrix words; m[5] = X, m[7] = Z */
} FootMatrix;

typedef struct {
    u8 pad0[0x18];
    s32 M[8];      /* part matrix at 0x18 */
    u8 pad1[0x10];
    s32 Workm[8];  /* worked matrix at 0x48; Workm[5] = X, Workm[7] = Z */
    u8 pad2[0x44];
} PartsWork;  /* 0xAC bytes per part */

void CompM(s32 *arg0, s32 *arg1, s32 *arg2);
u32 SquareRoot0(s32 arg0);
void RotMatrix(u8 *arg0, s32 *arg1);

void footSetPlayer(u8 *pPlayer, u32 mode, u32 footNo) {
    PartsWork *pParts;
    FootMatrix footMat;
    s32 dx;
    s32 dz;

    pParts = (PartsWork *)*(s32 *)(pPlayer + 0x198);
    RotMatrix(pPlayer + 0x74, (s32 *)(pPlayer + 0x24));
    CompM((s32 *)(pPlayer + 0x24), pParts->M, footMat.m);
    CompM(footMat.m, pParts[1].M, footMat.m);
    pParts += footNo * 3 + 4;
    CompM(footMat.m, pParts[-2].M, footMat.m);
    CompM(footMat.m, pParts[-1].M, footMat.m);
    CompM(footMat.m, pParts->M, footMat.m);
    if (mode == 0) {
        *(s32 *)(pPlayer + 0x38) = *(s32 *)(pPlayer + 0x38) - (footMat.m[5] - pParts->Workm[5]);
        *(s32 *)(pPlayer + 0x40) = *(s32 *)(pPlayer + 0x40) - (footMat.m[7] - pParts->Workm[7]);
    } else {
        dx = footMat.m[5] - pParts->Workm[5];
        dz = footMat.m[7] - pParts->Workm[7];
        *(s16 *)(pPlayer + 0x144) = SquareRoot0(dx * dx + dz * dz);
    }
}
