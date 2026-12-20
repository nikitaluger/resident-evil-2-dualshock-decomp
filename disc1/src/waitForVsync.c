extern s32 D_80011F14;
s32 biosB0Printf(s32 *arg0, s32 arg1);
s32 changeClearPad(s32 arg0);
s32 changeClearRCnt(s32 arg0, s32 arg1);

s32 waitForVsync(s32 arg0, s32 arg1) {
    volatile s32 sp10;

    arg1 <<= 0xF;
    sp10 = arg1;
    if (vsyncCount < arg0) {
        do {
            sp10 -= 1;
            if (sp10 == -1) {
                biosB0Printf(&D_80011F14, arg1);
                changeClearPad(0);
                changeClearRCnt(3, 0);
                return;
            }
        } while (vsyncCount < arg0);
    }
}
