/* identical to func_8003F428 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
void moveActorByVelocity(void *, s32);
void evalActorMotion(u8 *, u8 *, u8 *, u32);
u32 advanceAnimationFrame(u8 *, u32, u32, u32);
s32 playFootstepSound(s32, s32, u8 *);
extern s32 gGameStatusFlag[];
extern u16 gActorClimbFlag[];

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern SVECTOR D_80010F14;

/**
 * Player turn-align-then-step action: the first frame starts the turn (motion 0x70000 and status
 * flags), then the character's heading is rotated toward the nearest cardinal direction; once aligned
 * it switches to a 45-frame step that advances the animation and moves the actor, and the action
 * finishes when the timer expires. Footstep sounds play on pad bit 0x4000.
 */
void plTurnAlignStep(u8 *pEm) {
    u16 cdir;
    s16 timer;
    u8 dummy_tbl[2] = { 0, 3 };
    SVECTOR dummy_sv;
    s32 padState;

    dummy_sv = D_80010F14;
    (void) dummy_tbl;
    (void) dummy_sv;

    switch (*(u8 *) ((s8 *) pEm + 6)) {
    case 0:
        *(s32 *) ((s8 *) pEm + 0x14C) = 0x70000;
        *(u8 *) ((s8 *) pEm + 6) = 1;
        gGameStatusFlag[0] |= 0x40;
        *(u8 *) ((s8 *) pEm + 0x1D3) = (u8) (*(u8 *) ((s8 *) pEm + 0x1D3) | 0x80);
    case 1:
        cdir = *(u16 *) ((s8 *) pEm + 0x76);
        if (cdir & 0x200) {
            *(u16 *) ((s8 *) pEm + 0x76) = cdir + ((cdir >> 2) & 0xFF);
        } else {
            *(u16 *) ((s8 *) pEm + 0x76) = cdir - ((cdir >> 2) & 0xFF);
        }
        if ((*(u16 *) ((s8 *) pEm + 0x76) & 0x3E0) == 0) {
            *(u16 *) ((s8 *) pEm + 0x76) = *(u16 *) ((s8 *) pEm + 0x76) & 0xFF00;
            *(u8 *) ((s8 *) pEm + 6) = 2;
            *(u16 *) ((s8 *) pEm + 0x158) = 0x2D;
        }
        advanceAnimationFrame(pEm, *(u32 *) ((s8 *) pEm + 0x180), *(u32 *) ((s8 *) pEm + 0x184), 0x200);
        break;
    case 2:
        evalActorMotion(pEm, *(u8 **) ((s8 *) pEm + 0x180), *(u8 **) ((s8 *) pEm + 0x184), 0);
        advanceAnimationFrame(pEm, *(u32 *) ((s8 *) pEm + 0x180), *(u32 *) ((s8 *) pEm + 0x184), 0x200);
        timer = *(u16 *) ((s8 *) pEm + 0x158);
        *(u16 *) ((s8 *) pEm + 0x158) = timer - 1;
        if (timer == 0) {
            *(s32 *) ((s8 *) pEm + 4) = 1;
        }
        moveActorByVelocity(pEm, 0);
        break;
    }
    padState = **(s32 **) ((s8 *) pEm + 0x178);
    if (padState & 0x4000) {
        playFootstepSound(0, (((u32) (padState & 0x2000) >> 0xD) * 3) + 4, pEm);
        gActorClimbFlag[0] |= 2;
    }
}
