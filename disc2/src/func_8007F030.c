/* identical to func_8007F078 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8007EF8C (matched), with its names changed by decompdecomp */
void ssSetSeqVol(s16, s32, s32, s32);
extern s32 gSeqTrackWork;

void func_8007F030(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
    s8 *temp_a0;

    temp_a0 = (s8 *)*(&gSeqTrackWork + arg0) + (arg1 * 0xB0);
    if (*(s32 *)(temp_a0 + 0x98) != 1) {
        *(s16 *)(temp_a0 + 0x58) = arg2;
        *(s16 *)(temp_a0 + 0x5A) = arg3;
        return;
    }
    ssSetSeqVol((s16)(arg0 | (arg1 << 8)), arg2 & 0xFFFF, arg3 & 0xFFFF, 1);
}
