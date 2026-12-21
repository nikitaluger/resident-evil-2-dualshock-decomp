/* identical to func_800669B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);

/**
 * Steps a scripted-move animation for an actor: the first call initialises the motion state and
 * interpolation count, then each call advances the current animation frame and turns the actor by its
 * per-frame turn rate. When the motion ends it applies the end-of-motion turn and either finishes or
 * restarts the motion, depending on the script flags.
 */
void updateScriptedMotion(void *pEm, s32 pKan, s32 pSeq) {
    s32 sceFlags;
    s32 maskedFlag;
    s32 frameFlags;
s32 __repair_phase_temp_a3;
    s32 state;

    state = *(u8 *)((s8 *)pEm + 6);
    if (state != 1) {
        if ((state < 2) && (state == 0)) {
            *(u8 *)((s8 *)pEm + 6) = 1U;
            *(s8 *)((s8 *)pEm + 0x14E) = 7;
            if (*(u16 *)((s8 *)pEm + 0x1CC) & 0x40) {
                *(s8 *)((s8 *)pEm + 0x14E) = 0;
            }
            goto block_5;
        }
    } else {
block_5:
        __repair_phase_temp_a3 = ((*(u16 *)((s8 *)pEm + 0x1CC) & 0x80) != 0) << 0x10;
        if (advanceAnimationFrame(pEm, pKan, pSeq, __repair_phase_temp_a3 | 0x200) != 0) {
            *(u8 *)((s8 *)pEm + 6) = 2U;
            if (*(u16 *)((s8 *)pEm + 0x1CC) & 4) {
                *(u8 *)((s8 *)pEm + 6) = 1U;
            }
            *(u16 *)((s8 *)pEm + 0x76) = (u16)(*(u16 *)((s8 *)pEm + 0x76) + *(u16 *)((s8 *)pEm + 0x1D6));
        } else {
            sceFlags = *(u16 *)((s8 *)pEm + 0x1CC);
            if (sceFlags & 8) {
                maskedFlag = 0x80 & sceFlags; sceFlags = maskedFlag;
                frameFlags = sceFlags != 0;
                frameFlags <<= 0x10;
                if (advanceAnimationFrame(pEm, pKan, pSeq, frameFlags | 0x200) != 0) {
                    *(u8 *)((s8 *)pEm + 6) = 2U;
                    if (*(u16 *)((s8 *)pEm + 0x1CC) & 4) {
                        *(u8 *)((s8 *)pEm + 6) = 1U;
                    }
                    *(u16 *)((s8 *)pEm + 0x76) = (u16)(*(u16 *)((s8 *)pEm + 0x76) + *(u16 *)((s8 *)pEm + 0x1D6));
                }
            }
            *(u16 *)((s8 *)pEm + 0x76) = (u16)(*(u16 *)((s8 *)pEm + 0x76) + *(u16 *)((s8 *)pEm + 0x1D4));
        }
    }
}
