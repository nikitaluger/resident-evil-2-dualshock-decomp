/* identical to func_80086B38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80086768 (matched), with its names changed by decompdecomp */
void func_80086720(s32 *arg0, s32 arg1) {
    u8 frame[8];
    s32 i = arg1 - 1;

    if (arg1 != 0) {
        do {
            *arg0 = 0;
            i--;
            arg0++;
        } while (i != -1);
    }
}
