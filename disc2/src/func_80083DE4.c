/* identical to func_80083E2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D780C;
extern s16 D_800DCBFE;
extern u8 D_800D780C;
s32 func_80084D60(s16 arg0, s16 arg1);
s16 func_80083BE4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4);

s32 func_80083DE4(s16 seq_sep_no, s16 vabId, s16 prog, s16 pbend) {
    s16 voice;
    s32 count;

    func_80084D60(vabId, prog);
    D_800DCBFE = seq_sep_no;
    count = 0;
    for (voice = 0; voice < (s32)D_800D780C; voice++) {
        count += func_80083BE4(voice, seq_sep_no, vabId, prog, pbend);
    }
    return count;
}
