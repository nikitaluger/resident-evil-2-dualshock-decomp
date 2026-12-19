extern s32 D_800C3978;

u16 func_80095900(s32 arg0) {
    s32 temp_v1;
    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 >= 3) {
        return 0U;
    }
    temp_v1 <<= 4;
    temp_v1 += D_800C3978 + (arg0 & ~arg0);
    return *(u16 *)temp_v1;
}
