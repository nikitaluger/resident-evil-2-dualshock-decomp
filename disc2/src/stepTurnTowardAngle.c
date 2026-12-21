/* identical to stepTurnTowardAngle in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;

void stepTurnTowardAngle(u8 *arg0, s16 arg1, s16 arg2) {
    u16 Sa;
    u32 shifted_step;
    s32 recovered_step;

    shifted_step = (u32)arg2 << 16;
    recovered_step = (s32)shifted_step >> 16;
    if ((s8)((WORK_LH){ shifted_step >> 16 }).hi.h < 0) {
        arg2 = -recovered_step;
        arg1 = (arg1 + 0x800) & 0xFFF;
    }
    Sa = arg2 + (arg1 - *(u16 *)(arg0 + 0x76));
    if ((Sa & 0xFFF) < arg2 * 2) {
        *(u16 *)(arg0 + 0x76) = arg1;
    } else {
        *(u16 *)(arg0 + 0x76) -= arg2;
        if ((Sa & 0xFFF) < 0x801) {
            *(u16 *)(arg0 + 0x76) = *(u16 *)(arg0 + 0x76) + (arg2 + arg2);
        }
    }
}
