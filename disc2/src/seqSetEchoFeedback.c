/* identical to func_8007C018 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8007BF84 (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuSetReverbModeFeedback();

/**
 * Sequencer data-entry callback for echo feedback that reads the event value and applies it to the SPU
 * reverb feedback setting.
 */
void seqSetEchoFeedback(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, u8 arg12) {
    spuSetReverbModeFeedback(((u8 *)&arg3)[0x24]);
}
