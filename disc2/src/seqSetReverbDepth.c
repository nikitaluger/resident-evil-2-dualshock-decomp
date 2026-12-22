/* identical to func_8007BFA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 setSpuReverbMix();

/**
 * SEQ data-entry callback (DE_REV_DEPTH): sets both SPU reverb mix channels to the same depth value
 * from the sequence event.
 */
void seqSetReverbDepth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, u8 depth) {
    setSpuReverbMix(((u8 *)&arg3)[0x24], ((u8 *)&arg3)[0x24]);
}
