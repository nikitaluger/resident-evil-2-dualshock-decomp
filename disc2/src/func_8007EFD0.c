/* identical to func_8007F018 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gSeqTrackWork[];
void ssSetSeqVol(s32 arg0, u16 arg1, u16 arg2, s32 arg3);

void func_8007EFD0(s16 arg0, s16 arg1, s16 arg2) {
    u8 *score;

    score = gSeqTrackWork[arg0];
    if (*(s32 *)(score + 0x98) != 1) {
        *(s16 *)(score + 0x58) = arg1;
        *(s16 *)(score + 0x5A) = arg2;
    } else {
        ssSetSeqVol(arg0, arg1, arg2, 1);
    }
}
