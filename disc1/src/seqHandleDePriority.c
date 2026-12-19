void svmGetToneAtr(s16, s16, s16, s32 *);
void setVagAtr(s16, s16, s16, s32 *);

void seqHandleDePriority(s16 arg0, s16 arg1, s16 arg2, s32 arg3, u8 arg4, u8 arg5, u8 arg6,
                   u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12) {
    svmGetToneAtr(arg0, arg1, arg2, &arg3);
    *(u8 *)&arg3 = arg12;
    setVagAtr(arg0, arg1, arg2, &arg3);
}
