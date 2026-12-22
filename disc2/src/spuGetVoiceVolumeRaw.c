extern s32 gSpuRegisterBase;

/**
 * Reads the two 16-bit volume words of an SPU voice and writes them to leftOut
 * and rightOut with the 0x8000 sweep-enable flag removed, so callers see the
 * plain volume values instead of the raw register contents.
 */
void spuGetVoiceVolumeRaw(s32 voice, u16 *leftOut, u16 *rightOut) {
    u16 temp_a0_2;
    u16 temp_v1;
    u32 temp_a3;
    u32 temp_v1_2;
    u16 *temp_a0;

    temp_a0 = (u16 *)((voice * 0x10) + gSpuRegisterBase);
    temp_v1 = temp_a0[0];
    temp_a0_2 = temp_a0[1];
    temp_a3 = temp_v1 & 0xFFFF;
    if (temp_a3 >= 0x4000U) {
        u32 k = 0x8000;
        *leftOut = temp_a3 - k;
    } else {
        *leftOut = temp_v1;
    }
    temp_v1_2 = temp_a0_2 & 0xFFFF;
    if (temp_v1_2 >= 0x4000U) {
        u32 k = 0x8000;
        *rightOut = temp_v1_2 - k;
        return;
    }
    *rightOut = temp_a0_2;
}
