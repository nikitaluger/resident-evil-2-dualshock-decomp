s32 SsIsEos(s16 arg0, s16 arg1);
void SsSeqPauseWrapper(s16 arg0);
void SsSeqReplayWrapper(s16 arg0);
void SsSeqSetVol(s16 arg0, s16 arg1, s16 arg2);
extern u8 D_800D75C0[];
extern u8 D_800D75C4[];
extern u8 gVolumeBgm;

void func_8005CE30(s32 arg0) {
    s16 temp_a1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    char *var_s1;
    char *var_s0;
    char *base;

    var_s4 = 5;
    var_s3 = 1;
    base = (char *)D_800D75C0;
    var_s1 = base + 0x18;
    var_s0 = base + 0x1A;
    var_s2 = 0x18;
    do {
        var_s1 -= 8;
        var_s0 -= 8;
        var_s2 -= 8;
        if (arg0 != 0) {
            if (*(u8 *)var_s1 == var_s4) {
                temp_a1 = (s16)((*(u16 *)(D_800D75C4 + var_s2) * gVolumeBgm) / 100);
                SsSeqSetVol((s16) *(s8 *)var_s0, temp_a1, temp_a1);
                SsSeqReplayWrapper((s16) *(s8 *)var_s0);
                *(u8 *)var_s1 = (u8)var_s3;
            }
        } else if ((*(u8 *)var_s1 == var_s3) && ((SsIsEos((s16) *(s8 *)var_s0, 0) << 0x10) != 0)) {
            SsSeqSetVol((s16) *(s8 *)var_s0, 0, 0);
            SsSeqPauseWrapper((s16) *(s8 *)var_s0);
            *(u8 *)var_s1 = (u8)var_s4;
        }
    } while (var_s1 != (char *)D_800D75C0);
}
