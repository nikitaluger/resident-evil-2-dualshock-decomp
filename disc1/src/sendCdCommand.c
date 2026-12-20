/* identical to func_8008C158 (matched), with its names changed by decompdecomp */
s32 dsCQEnqueue(s32, s32, s32, s32);
s32 dsCQGetResult(s32, s32);

s32 sendCdCommand(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = dsCQEnqueue(arg0 & 0xFF, arg1, 0, 0);
    if (temp_v0_2 == 0) {
        return 0;
    }
    do {
        temp_v0 = dsCQGetResult(temp_v0_2, arg2) & 0xFF;
    } while (temp_v0 == 0);
    return temp_v0 == 2;
}
