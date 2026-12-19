void spuSetVoiceAttr(s32 *arg0, s32 arg1);
void func_80083690(s32 arg0);
extern char D_800CBCD2[];
extern char gSpuVoiceUnk6[];
extern char D_800CBCE0[];
extern char D_800CBCE2[];
extern char D_800CBCE4[];
extern char D_800CBCE6[];
extern s16 gSvCurVoice;
extern u8 gSvMaxVoice;

void func_8007F358(s32 arg0) {
    struct {
        s32 sp10;
        s32 sp14;
        s16 sp18;
        s16 sp1A;
        char pad0[8];
        s16 sp24;
        char pad1[6];
        s32 sp2C;
        char pad2[0x1A];
        u16 sp4A;
        s16 sp4C;
    } sp;
    s16 var_s0;
    s32 temp_v0_2;

    sp.sp14 = 0x60093;
    var_s0 = 0;
    sp.sp24 = 0x1000;
    sp.sp2C = 0x1000;
    sp.sp4A = 0x80FF;
    sp.sp18 = 0;
    sp.sp1A = 0;
    sp.sp4C = 0x4000;
    if (gSvMaxVoice != 0) {
        do {
            temp_v0_2 = var_s0 * 0x36;
            *(s16 *)(D_800CBCD2 + temp_v0_2) = 0x18;
            *(s16 *)(gSpuVoiceUnk6 + temp_v0_2) = 0;
            *(s16 *)(D_800CBCE0 + temp_v0_2) = 0xFF;
            *(s16 *)(D_800CBCE2 + temp_v0_2) = 0;
            *(s16 *)(D_800CBCE4 + temp_v0_2) = 0;
            *(s16 *)(D_800CBCE6 + temp_v0_2) = 0xFF;
            sp.sp10 = 1 << var_s0;
            spuSetVoiceAttr(&sp.sp10, var_s0);
            gSvCurVoice = var_s0;
            func_80083690(1);
            var_s0++;
        } while (var_s0 < (s32)gSvMaxVoice);
    }
}
