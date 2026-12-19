s32 spuSetKey(s32 arg0, s32 arg1);
s32 func_80079694(s32 arg0);
void SpuGetVoiceAttr(s32 *arg0);
extern char D_800D4F18[];

void func_800597A4(void) {
    s32 i;
    s32 Ofs;
    u32 voice_bit;
    s32 Voice_info[16];

    i = 24;
    do {
        i--;
        voice_bit = 1 << i;
        if (func_80079694(voice_bit) != 0) {
            Voice_info[0] = voice_bit;
            SpuGetVoiceAttr(Voice_info);
            if ((u32)(Voice_info[7] + 0xFFFEBBBF) <= 0x2980E) {
                spuSetKey(0, voice_bit);
            }
        }
    } while (i != 0);
    i = 24;
    do {
        i--;
        Ofs = i * 0x20;
        if ((*(s16 *)(D_800D4F18 + Ofs + 4) != 4) || (*(u8 *)(D_800D4F18 + Ofs + 1) != 3)) {
            *(u8 *)(D_800D4F18 + Ofs) = 0;
            *(s16 *)(D_800D4F18 + Ofs + 0x12) = 0;
        }
    } while (i != 0);
}
