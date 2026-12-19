extern u32 gSioTimerStart;
extern u32 gSioTimeout;

s32 sioTimeoutElapsed(void) {
    u32 var_a0;

    var_a0 = *(volatile u16 *)0x1F801120 & 0xFFFF;
    if (var_a0 < gSioTimerStart) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            var_a0 += *(volatile u16 *)0x1F801128;
        } else {
            var_a0 += 0x10000;
        }
    }
    if ((*(volatile u16 *)0x1F801124 & 0x200) != 0) {
        return (var_a0 - gSioTimerStart) >= gSioTimeout;
    } else {
        return ((var_a0 - gSioTimerStart) >> 3) >= gSioTimeout;
    }
}
