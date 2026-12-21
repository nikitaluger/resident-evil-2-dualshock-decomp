/* identical to getTurnDirection in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s16 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

/* Computes the turn direction toward a target position: returns +turnRate, -turnRate, or 0 if already facing the target within the allowed angle error. */ s32 getTurnDirection(u8 *enemyWork, s32 targetX, s32 targetZ, s16 turnRate) {
    s16 targetDir;
    u32 angleError;

    targetDir = getDirectionAngle(*(s16 *)(enemyWork + 0x38), *(s16 *)(enemyWork + 0x40), (s16)targetX, (s16)targetZ);
    angleError = (u16)(turnRate + (targetDir - *(u16 *)(enemyWork + 0x76))) & 0xFFF;
    if ((s32)angleError < turnRate * 2) {
        return 0;
    }
    if (angleError > 0x800) {
        return -turnRate;
    }
    return turnRate;
}
