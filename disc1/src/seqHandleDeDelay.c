/* identical to seqHandleDeRevType (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuSetReverbModeDelay();

/* SEQ delay-effect command handler: reads the delay byte from the command buffer and applies the SPU reverb echo delay. */ void seqHandleDeDelay(s32 arg0, s32 arg1, s32 arg2, s32 cmd, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, u8 arg12) {
    spuSetReverbModeDelay(((u8 *)&cmd)[0x24]);
}
