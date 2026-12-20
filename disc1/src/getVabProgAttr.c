s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 gSvVabUsed[];
extern u8 *gSvProgAtr;

/**
 * Copies a VAB program's attribute fields into the output buffer after selecting the program, or
 * returns -1 if the VAB is not loaded.
 */
s32 getVabProgAttr(s16 arg0, s16 arg1, u8 *arg2) {
    s32 progOffset;

    if (gSvVabUsed[arg0] == 1) {
        svmVSetUp(arg0, arg1);
        progOffset = arg1 * 0x10;
        arg2[0] = *(u8 *)(progOffset + (s32)gSvProgAtr);
        arg2[1] = *(u8 *)(progOffset + (s32)gSvProgAtr + 1);
        arg2[2] = *(u8 *)(progOffset + (s32)gSvProgAtr + 2);
        arg2[3] = *(u8 *)(progOffset + (s32)gSvProgAtr + 3);
        arg2[4] = *(u8 *)(progOffset + (s32)gSvProgAtr + 4);
        *(u16 *)(arg2 + 6) = *(u16 *)(progOffset + (s32)gSvProgAtr + 6);
        return 0;
    }
    return -1;
}
