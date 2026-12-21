typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;

/* Turns an actor's facing angle (at actor+0x76, the cdirY field) toward targetAngle by at most step per frame, wrapping at 4096 degrees; snaps to the target when within reach. Used by player and enemy turn routines. */ void turnAngleToward(u8 *actor, s16 targetAngle, s16 step) {
    u16 delta;
    u32 shiftedStep;
    s32 recoveredStep;

    shiftedStep = (u32)step << 16;
    recoveredStep = (s32)shiftedStep >> 16;
    if ((s8)((WORK_LH){ shiftedStep >> 16 }).hi.h < 0) {
        step = -recoveredStep;
        targetAngle = (targetAngle + 0x800) & 0xFFF;
    }
    delta = step + (targetAngle - *(u16 *)(actor + 0x76));
    if ((delta & 0xFFF) < step * 2) {
        *(u16 *)(actor + 0x76) = targetAngle;
    } else {
        *(u16 *)(actor + 0x76) -= step;
        if ((delta & 0xFFF) < 0x801) {
            *(u16 *)(actor + 0x76) = *(u16 *)(actor + 0x76) + (step + step);
        }
    }
}
