extern s16 D_800DCC46;
extern u8 gSvMaxVoice;
s32 svmVSetUp(s16 arg0, s16 arg1);
s16 svmApplyPitchBend(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4);

s32 func_80083E2C(s16 seq_sep_no, s16 vabId, s16 prog, s16 pbend) {
    s16 voice;
    s32 count;

    svmVSetUp(vabId, prog);
    D_800DCC46 = seq_sep_no;
    count = 0;
    for (voice = 0; voice < (s32)gSvMaxVoice; voice++) {
        count += svmApplyPitchBend(voice, seq_sep_no, vabId, prog, pbend);
    }
    return count;
}
