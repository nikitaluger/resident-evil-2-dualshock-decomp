void mojiPrintf(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

void printText(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg2 <<= 4;
    arg3 |= 0x200;
    mojiPrintf(arg0, arg1, arg2 | arg3, &arg4);
}
