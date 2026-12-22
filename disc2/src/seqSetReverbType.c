/* identical to func_8007C018 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s16 spuSetReverbMode(s16 mode);

/**
 * SEQ data-entry callback (DE_REV_TYPE): sets the SPU reverb type/mode to the value
 * byte the sequence event passed as the 13th callback argument.
 */
void seqSetReverbType(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, u8 revType) {
    spuSetReverbMode(((u8 *)&arg3)[0x24]);
}
