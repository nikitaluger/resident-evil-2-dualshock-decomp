/* identical to func_80064D98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80062DCC (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);

void func_80064D70(u8 *arg0, s32 arg1, s32 arg2) {
    switch (arg0[6]) {
    case 0:
        *(s32 *)(arg0 + 0x14C) = 0x70006;
        arg0[6] = 1;
        *(s32 *)(arg0 + 0x144) = 0;
    case 1:
        arg0[6] += advanceAnimationFrame(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0[6] = 4;
        break;
    case 4:
        *(s32 *)(arg0 + 0x14C) = 0x70006;
        arg0[6] = 5;
    case 5:
        arg0[6] += advanceAnimationFrame(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        *(s32 *)(arg0 + 4) = 1;
        break;
    }
}
