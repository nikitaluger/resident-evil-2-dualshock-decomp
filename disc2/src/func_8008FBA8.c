/* identical to func_8008FBF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008FBA8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(s8 *)((s8 *)arg0 + 3) = 1;
    *(s32 *)((s8 *)arg0 + 4) = 0xE1000000 | (arg2 ? 0x200 : 0) | (arg1 ? 0x400 : 0) | (arg3 & 0x9FF);
}
