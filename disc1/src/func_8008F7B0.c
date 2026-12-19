u8 *func_8008F7B0(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    *(s16 *)(arg0 + 0x0) = arg1;
    *(s16 *)(arg0 + 0x2) = arg2;
    *(s16 *)(arg0 + 0x4) = arg3;
    *(s16 *)(arg0 + 0x8) = 0;
    *(s16 *)(arg0 + 0xA) = 0;
    *(s16 *)(arg0 + 0xC) = 0;
    *(s16 *)(arg0 + 0xE) = 0;
    *(u8 *)(arg0 + 0x11) = 0;
    *(u8 *)(arg0 + 0x10) = 0;
    *(u8 *)(arg0 + 0x13) = 0;
    *(u8 *)(arg0 + 0x12) = 0;
    *(s16 *)(arg0 + 0x6) = arg4;
    return arg0;
}
