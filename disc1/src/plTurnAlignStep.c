void moveByFacingXZ(void *, s32);
void updateMotionVelocity(u8 *, u8 *, u8 *, u32);
u32 updateMotionSequence(u8 *, u32, u32, u32);
s32 playFootstepSE(s32, s32, u8 *);
extern s32 gGameStatusFlags[];
extern u16 Room_player_flg[];

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern SVECTOR gZeroVec4;

/**
 * Player action routine: snaps the facing angle (0x76) to the nearest 90-degree
 * direction, then plays a 45-frame step motion that moves the character along its
 * facing. On the last frame it signals the action as finished (flag at +4) and
 * plays the footstep SE when the motion sequence triggers one.
 */
void plTurnAlignStep(u8 *pEm) {
    u16 cdirY;
    s16 timerOld;
    u8 dummy_tbl[2] = { 0, 3 };
    SVECTOR dummy_sv;
    s32 seqFlags;

    dummy_sv = gZeroVec4;
    (void) dummy_tbl;
    (void) dummy_sv;

    switch (*(u8 *) ((s8 *) pEm + 6)) {
    case 0:
        *(s32 *) ((s8 *) pEm + 0x14C) = 0x70000;
        *(u8 *) ((s8 *) pEm + 6) = 1;
        gGameStatusFlags[0] |= 0x40;
        *(u8 *) ((s8 *) pEm + 0x1D3) = (u8) (*(u8 *) ((s8 *) pEm + 0x1D3) | 0x80);
    case 1:
        cdirY = *(u16 *) ((s8 *) pEm + 0x76);
        if (cdirY & 0x200) {
            *(u16 *) ((s8 *) pEm + 0x76) = cdirY + ((cdirY >> 2) & 0xFF);
        } else {
            *(u16 *) ((s8 *) pEm + 0x76) = cdirY - ((cdirY >> 2) & 0xFF);
        }
        if ((*(u16 *) ((s8 *) pEm + 0x76) & 0x3E0) == 0) {
            *(u16 *) ((s8 *) pEm + 0x76) = *(u16 *) ((s8 *) pEm + 0x76) & 0xFF00;
            *(u8 *) ((s8 *) pEm + 6) = 2;
            *(u16 *) ((s8 *) pEm + 0x158) = 0x2D;
        }
        updateMotionSequence(pEm, *(u32 *) ((s8 *) pEm + 0x180), *(u32 *) ((s8 *) pEm + 0x184), 0x200);
        break;
    case 2:
        updateMotionVelocity(pEm, *(u8 **) ((s8 *) pEm + 0x180), *(u8 **) ((s8 *) pEm + 0x184), 0);
        updateMotionSequence(pEm, *(u32 *) ((s8 *) pEm + 0x180), *(u32 *) ((s8 *) pEm + 0x184), 0x200);
        timerOld = *(u16 *) ((s8 *) pEm + 0x158);
        *(u16 *) ((s8 *) pEm + 0x158) = timerOld - 1;
        if (timerOld == 0) {
            *(s32 *) ((s8 *) pEm + 4) = 1;
        }
        moveByFacingXZ(pEm, 0);
        break;
    }
    seqFlags = **(s32 **) ((s8 *) pEm + 0x178);
    if (seqFlags & 0x4000) {
        playFootstepSE(0, (((u32) (seqFlags & 0x2000) >> 0xD) * 3) + 4, pEm);
        Room_player_flg[0] |= 2;
    }
}
