/**
 * VBlank-synchronized timer: arg0<0 returns the current tick count, arg0==1 returns
 * elapsed ticks since the timer base, arg0>0 waits for arg0 VBlanks before returning.
 */
s32 setTimerIrq(s32 arg0, s32 arg1);

extern volatile s32 *pGpuStat;
extern volatile s32 *pTimer1Counter;
extern s32 gTimerBase;
extern volatile s32 gTickCount;
extern s32 gLastVblankTick;

s32 vblankTimer(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 var_a1;
    s32 result;

    temp_s0 = *pGpuStat;
    temp_s1 = (*pTimer1Counter - gTimerBase) & 0xFFFF;
    if (arg0 < 0) {
        return gTickCount;
    }
    if (arg0 == 1) {
        return temp_s1;
    }
    if (arg0 > 0) {
        result = gLastVblankTick - 1;
        var_a1 = result + arg0;
    } else {
        var_a1 = gLastVblankTick;
    }
    setTimerIrq(var_a1, arg0 > 0 ? arg0 - 1 : 0);
    temp_s0 = *pGpuStat;
    setTimerIrq(gTickCount + 1, 1);
    if ((temp_s0 & 0x400000) && ((temp_s0 ^ *pGpuStat) >= 0)) {
        do {
        } while (!((temp_s0 ^ *pGpuStat) & 0x80000000));
    }
    gLastVblankTick = gTickCount;
    result = temp_s1;
    gTimerBase = *pTimer1Counter;
    return result;
}
