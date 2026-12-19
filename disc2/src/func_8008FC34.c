/* identical to func_8008FC7C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008FC34(u8 *arg0, u8 *arg1) {
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = (*(s16 *)(arg1 + 4) * *(s16 *)(arg1 + 6) + 1) / 2;
    var_v1 = temp_v0 + 4;
    if ((u32)temp_v0 >= 0xD) {
        var_v1 = 0;
    }
    *(s8 *)(arg0 + 3) = var_v1;
    *(s32 *)(arg0 + 4) = 0xA0000000;
    *(s32 *)(arg0 + 8) = *(s32 *)arg1;
    *(s32 *)(arg0 + 0xC) = *(s32 *)(arg1 + 4);
    *(s32 *)(arg0 + (var_v1 *= 4)) = 0x01000000;
}
