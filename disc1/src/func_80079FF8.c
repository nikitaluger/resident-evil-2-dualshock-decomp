void func_8007A188(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
s16 SsVmGetSeqVol(s16 arg0, u16 *arg1, u16 *arg2);
extern char gSeqChannels[];

void func_80079FF8(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 sp10;
    u16 sp12;
    s16 var_s2;

    var_s2 = arg2;
    SsVmGetSeqVol((s16)(arg0 | (arg1 << 8)), &sp10, &sp12);
    if (sp10 < arg2) {
        var_s2 = sp10;
    } else if (sp12 < arg2) {
        var_s2 = sp12;
    }
    func_8007A188(arg0, arg1, var_s2, arg3);
    *(s32 *)(*(u8 **)((char *)gSeqChannels + arg0 * 4) + arg1 * 0xB0 + 0x98) |= 0x20;
    *(s32 *)(*(u8 **)((char *)gSeqChannels + arg0 * 4) + arg1 * 0xB0 + 0x98) &= ~0x10;
}
