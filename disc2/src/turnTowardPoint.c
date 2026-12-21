/* identical to turnTowardPoint in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;
s16 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

/**
 * Rotates an entity's yaw toward a world X/Z point by up to turnStep per call, snapping when the
 * remaining angle is within one step. A negative turnStep uses its magnitude but turns away from the
 * point instead.
 */
void turnTowardPoint(u8 *entity, s32 targetX, s32 targetZ, s16 turnStep) {
    register s16 targetAngle;
    u16 angleDelta;
    u32 shiftedStep;
    s32 stepMagnitude;

    targetAngle = getDirectionAngle(*(s16 *)(entity + 0x38), *(s16 *)(entity + 0x40), (s16)targetX, (s16)targetZ);
    shiftedStep = (u32)turnStep << 16;
    stepMagnitude = (s32)shiftedStep >> 16;
    if ((s8)((WORK_LH){ shiftedStep >> 16 }).hi.h < 0) {
        turnStep = -stepMagnitude;
        targetAngle = (targetAngle + 0x800) & 0xFFF;
    }
    angleDelta = turnStep + (targetAngle - *(u16 *)(entity + 0x76));
    if ((angleDelta & 0xFFF) < turnStep * 2) {
        *(u16 *)(entity + 0x76) = targetAngle;
    } else {
        *(u16 *)(entity + 0x76) -= turnStep;
        if ((angleDelta & 0xFFF) < 0x801) {
            *(u16 *)(entity + 0x76) = *(u16 *)(entity + 0x76) + (turnStep + turnStep);
        }
    }
}
