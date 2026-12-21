/* identical to func_8003FC3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CFCFE;
s32 isActionInputPressed(void);
void moveActorByVelocity(void *arg0, s32 arg1);
s32 advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void soundEffect(s32 arg0, void *arg1);

/**
 * Knockdown action for the player: runs the multi-state sequence that sets the motion id, plays the
 * fall sound, advances the animation, counts the knockdown timer down and lets the player shorten the
 * get-up wait by mashing the action button until the actor is standing again.
 */
void plMoveKnockdown(void *arg0) {
    u8 *pWork;
    s32 temp_v0;

    pWork = arg0;
    switch (*(u8 *)((s8 *)pWork + 6)) {
    case 0:
        *(s32 *)((s8 *)pWork + 0x14C) = 0x30005;
        *(u8 *)((s8 *)pWork + 6) = 1;
        *(s16 *)((s8 *)pWork + 0x144) = 0x190;
        *(s16 *)((s8 *)pWork + 0x146) = 0;
        *(s16 *)((s8 *)pWork + 0x148) = 0;
        *(u8 *)((s8 *)pWork + 0x1D3) |= 0x80;
        *(u8 *)((s8 *)pWork + 0x1C0) |= 0x12;
        soundEffect(0x4020001, pWork + 0x38);
        *(s32 *)pWork &= -5;
    case 1:
        if (*(u8 *)((s8 *)pWork + 0x14D) == 5 && D_800CFCFE == 3) {
            soundEffect(0x4020001, pWork + 0x38);
        }
        moveActorByVelocity(pWork, 0);
        *(u8 *)((s8 *)pWork + 6) += advanceAnimationFrame(pWork, *(s32 *)((s8 *)pWork + 0x188), *(s32 *)((s8 *)pWork + 0x18C), 0x400);
        if (*(u8 *)((s8 *)pWork + 0x14E) != 0) {
            *(s16 *)((s8 *)pWork + 0x144) -= 0x14;
        } else {
            *(s16 *)((s8 *)pWork + 0x144) -= 0x32;
        }
        if (*(s16 *)((s8 *)pWork + 0x144) < 0) {
            *(s16 *)((s8 *)pWork + 0x144) = 0;
        }
        break;
    case 2:
        *(s32 *)((s8 *)pWork + 0x14C) = 0x30004;
        *(u8 *)((s8 *)pWork + 6) = 3;
        *(s16 *)((s8 *)pWork + 0x158) = 0x1E;
        if (*(s16 *)((s8 *)pWork + 0x156) < 0x96) {
            *(s16 *)((s8 *)pWork + 0x158) = 0x3C;
        }
        if (*(s16 *)((s8 *)pWork + 0x156) < 0x46) {
            *(s16 *)((s8 *)pWork + 0x158) += 0x32;
        }
        if (*(s16 *)((s8 *)pWork + 0x156) < 0x1E) {
            *(s16 *)((s8 *)pWork + 0x158) += 0x32;
        }
        if (*(s16 *)((s8 *)pWork + 0x156) == 0) {
            *(s16 *)((s8 *)pWork + 0x158) += 0x64;
        }
    case 3:
        advanceAnimationFrame(pWork, *(s32 *)((s8 *)pWork + 0x188), *(s32 *)((s8 *)pWork + 0x18C), 0x10400);
        temp_v0 = isActionInputPressed();
        *(s16 *)((s8 *)pWork + 0x158) = *(u16 *)((s8 *)pWork + 0x158) - 1 - temp_v0 * 3;
        if (*(s16 *)((s8 *)pWork + 0x158) < 0) {
            *(u8 *)((s8 *)pWork + 6) = 4;
        }
        break;
    case 4:
        *(s32 *)((s8 *)pWork + 0x14C) = 0x30001;
        *(u8 *)((s8 *)pWork + 6) = 5;
        *(u8 *)((s8 *)pWork + 0x1D3) = 0;
    case 5:
        if (advanceAnimationFrame(pWork, *(s32 *)((s8 *)pWork + 0x188), *(s32 *)((s8 *)pWork + 0x18C), 0x400) != 0) {
            *(u8 *)((s8 *)pWork + 6) = 6;
            *(s32 *)((s8 *)pWork + 0x14C) = 0x30006;
        }
        break;
    case 6:
        if (advanceAnimationFrame(pWork, *(s32 *)((s8 *)pWork + 0x108), *(s32 *)((s8 *)pWork + 0x17C), 0x10400) != 0) {
            *(s32 *)((s8 *)pWork + 4) = 1;
            *(u8 *)((s8 *)pWork + 0x1D3) = 0;
            *(u8 *)((s8 *)pWork + 0x1C0) &= 0xED;
        }
        break;
    }
}
