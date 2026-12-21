/* identical to func_8007B46C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void svmGetToneAtr(s16, s16, s16, s32 *);
void svmSetToneAtr(s16, s16, s16, s32 *);

/* Sequence controller data-entry callback DE_PRIORITY: copies the tone attribute record of (prog, tone) to a local, sets byte 0x18 to the new priority, and writes the record back via svmGetToneAtr/svmSetToneAtr. */ void seqSetTonePrio(s16 prog, s16 tone, s16 toneOfs, s32 attr, u8 arg4, u8 arg5, u8 arg6,
                   u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 prio) {
    svmGetToneAtr(prog, tone, toneOfs, &attr);
    *(u8 *)&attr = prio;
    svmSetToneAtr(prog, tone, toneOfs, &attr);
}
