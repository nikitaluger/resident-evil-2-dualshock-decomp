/* identical to stepTurnTowardAngle in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;

/* Steps an actor's facing angle toward a target angle by `step` degrees, using the shortest 12-bit rotation direction. When `step` is negative it adds 0x800 to the target to pick the opposite direction. Returns nothing; writes the new facing back to self->facingAngle (offset 0x76). */ void stepTurnTowardAngle(u8 *self, s16 targetAngle, s16 step) {
    u16 delta;
    u32 shifted_step;
    s32 recovered_step;

    shifted_step = (u32)step << 16;
    recovered_step = (s32)shifted_step >> 16;
    if ((s8)((WORK_LH){ shifted_step >> 16 }).hi.h < 0) {
        step = -recovered_step;
        targetAngle = (targetAngle + 0x800) & 0xFFF;
    }
    delta = step + (targetAngle - *(u16 *)(self + 0x76));
    if ((delta & 0xFFF) < step * 2) {
        *(u16 *)(self + 0x76) = targetAngle;
    } else {
        *(u16 *)(self + 0x76) -= step;
        if ((delta & 0xFFF) < 0x801) {
            *(u16 *)(self + 0x76) = *(u16 *)(self + 0x76) + (step + step);
        }
    }
}
