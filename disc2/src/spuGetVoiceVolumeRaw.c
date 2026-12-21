/* identical to func_80081714 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuRegisters;

void spuGetVoiceVolumeRaw(s32 arg0, u16 *arg1, u16 *arg2) {
    u16 temp_a0_2;
    u16 temp_v1;
    u32 temp_a3;
    u32 temp_v1_2;
    u16 *temp_a0;

    temp_a0 = (u16 *)((arg0 * 0x10) + gSpuRegisters);
    temp_v1 = temp_a0[0];
    temp_a0_2 = temp_a0[1];
    temp_a3 = temp_v1 & 0xFFFF;
    if (temp_a3 >= 0x4000U) {
        u32 k = 0x8000;
        *arg1 = temp_a3 - k;
    } else {
        *arg1 = temp_v1;
    }
    temp_v1_2 = temp_a0_2 & 0xFFFF;
    if (temp_v1_2 >= 0x4000U) {
        u32 k = 0x8000;
        *arg2 = temp_v1_2 - k;
        return;
    }
    *arg2 = temp_a0_2;
}
