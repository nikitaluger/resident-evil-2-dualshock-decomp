/* identical to func_8002FA28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void formatMojiText(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

void func_8002FA44(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg2 <<= 4;
    arg3 |= 0x200;
    formatMojiText(arg0, arg1, arg2 | arg3, &arg4);
}
