s16 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

/**
 * Chooses the turn direction for an enemy that wants to face a target point. It gets the target angle
 * from the enemy's position, wraps the angular error against its current facing (cdirY at +0x76) into
 * 0..0xFFF with a maxTurn bias, and returns 0 when already within maxTurn*2, otherwise +/-maxTurn
 * toward the shorter side.
 */
s32 getTurnDirection(u8 *pEnemy, s32 vecX, s32 vecZ, s16 maxTurn) {
    s16 targetDir;
    u32 angleError;

    targetDir = getDirectionAngle(*(s16 *)(pEnemy + 0x38), *(s16 *)(pEnemy + 0x40), (s16)vecX, (s16)vecZ);
    angleError = (u16)(maxTurn + (targetDir - *(u16 *)(pEnemy + 0x76))) & 0xFFF;
    if ((s32)angleError < maxTurn * 2) {
        return 0;
    }
    if (angleError > 0x800) {
        return -maxTurn;
    }
    return maxTurn;
}
