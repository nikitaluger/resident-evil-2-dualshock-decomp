typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;
s16 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

/**
 * Turns an actor's facing angle (work+0x76) toward the point (targetX,targetZ) by at most turnStep per
 * call. The desired direction comes from getDirectionAngle using the actor position at
 * work+0x38/+0x40; the step is snapped when the target is within reach and wrapped across the 0x1000
 * angle circle otherwise. A negative turnStep turns the opposite way.
 */
void turnTowardPoint(u8 *pWork, s32 targetX, s32 targetZ, s16 turnStep) {
    register s16 targetDir;
    u16 turnDist;
    u32 shiftedStep;
    s32 stepSigned;

    targetDir = getDirectionAngle(*(s16 *)(pWork + 0x38), *(s16 *)(pWork + 0x40), (s16)targetX, (s16)targetZ);
    shiftedStep = (u32)turnStep << 16;
    stepSigned = (s32)shiftedStep >> 16;
    if ((s8)((WORK_LH){ shiftedStep >> 16 }).hi.h < 0) {
        turnStep = -stepSigned;
        targetDir = (targetDir + 0x800) & 0xFFF;
    }
    turnDist = turnStep + (targetDir - *(u16 *)(pWork + 0x76));
    if ((turnDist & 0xFFF) < turnStep * 2) {
        *(u16 *)(pWork + 0x76) = targetDir;
    } else {
        *(u16 *)(pWork + 0x76) -= turnStep;
        if ((turnDist & 0xFFF) < 0x801) {
            *(u16 *)(pWork + 0x76) = *(u16 *)(pWork + 0x76) + (turnStep + turnStep);
        }
    }
}
