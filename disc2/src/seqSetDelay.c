/* identical to func_8007C018 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 spuSetReverbDelay();

/**
 * SEQ data-entry callback (DE_DELAY): applies the event's value byte to the SPU
 * reverb delay setting.
 */
void seqSetDelay(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, u8 arg12) {
    spuSetReverbDelay(((u8 *)&arg3)[0x24]);
}
