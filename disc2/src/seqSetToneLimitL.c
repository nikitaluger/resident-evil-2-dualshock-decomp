/* identical to func_8007B5B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 w;
    u8 pad[2];
    u8 b;
    u8 c;
} S8;

void svmGetToneAtr(s16, s16, s16, S8 *);
void svmSetToneAtr(s16, s16, s16, S8 *);

/* Sequence controller data-entry callback DE_LIMITL: copies the tone attribute record of (prog, tone) to a local, sets byte 0x14 to the new lower limit value, and writes the record back via svmGetToneAtr/svmSetToneAtr. */ void seqSetToneLimitL(s16 prog, s16 tone, s16 toneOfs, S8 attr, u8 arg5, u8 arg6, u8 arg7,
                   u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 value) {
    svmGetToneAtr(prog, tone, toneOfs, &attr);
    attr.b = value;
    svmSetToneAtr(prog, tone, toneOfs, &attr);
}
