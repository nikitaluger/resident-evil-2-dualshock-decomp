void func_80083638(u8 arg0);
s32 func_80083690(s32 arg0, s32 arg1);
extern char gSpuVoices[];
extern char D_800CBCDE[];
extern char D_800CBCE0[];
extern char D_800CBCE4[];
extern char D_800CBCE8[];
extern s16 gSvCurVoice;
extern u8 gSvMaxVoice;

s32 func_80082CD8(s32 arg0_in, s32 arg1_in, s32 arg2_in, s32 arg3_in) {
    volatile u64 scratch;
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s32 arg3;
    s32 temp_a1;
    s32 var_s0;
    s32 var_s1;
    u8 temp_a0;
    arg0 = arg0_in;
    arg1 = arg1_in;
    arg2 = arg2_in;
    arg3 = arg3_in;

    var_s0 = 0;
    var_s1 = 0;
    if (gSvMaxVoice != 0) {
        do {
            temp_a0 = var_s0 & 0xFF;
            temp_a1 = temp_a0 * 0x36;
            if ((*(s16 *)(D_800CBCDE + temp_a1) == (arg3 & 0xFFFF)) && (*(s16 *)(D_800CBCE4 + temp_a1) == arg2) && (*(s16 *)(D_800CBCE0 + temp_a1) == arg0) && (*(s16 *)(D_800CBCE8 + temp_a1) == arg1)) {
                if (*(s16 *)(gSpuVoices + temp_a1) == 0xFF) {
                    var_s1 += 1;
                    func_80083638(temp_a0);
                    var_s0 += 1;
                } else {
                    gSvCurVoice = var_s0 & 0xFF;
                    func_80083690(0, temp_a1);
                    var_s1 += 1;
                    goto block_9;
                }
            } else {
block_9:
                var_s0 += 1;
            }
        } while ((u32) ((temp_a1 = var_s0) & 0xFF) < (u8) gSvMaxVoice);
    }
    return var_s1;
}
