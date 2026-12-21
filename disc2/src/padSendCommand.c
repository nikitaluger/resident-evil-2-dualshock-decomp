/* identical to func_80097DD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void padSendCommand(u8 *arg0) {
    s32 var_v0;
    u8 *var_v1;
    s32 fill;

    if (arg0[0x49] != 0) {
        var_v1 = arg0 + 0x5D;
        fill = 0xFF;
        var_v0 = 5;
        arg0[0x49] = 0;
        arg0[0x46] = 0;
        *(s16 *)(arg0 + 0xE6) = 0;
        *(s32 *)(arg0 + 0x14) = 0;
        *(s32 *)(arg0 + 0x18) = 0;
        arg0[0xE3] = 0;
        arg0[0xE4] = 0;
        *(s16 *)(arg0 + 0xE6) = 0;
        arg0[0xE9] = 0;
        arg0[0xEA] = 0;
        *(s32 *)arg0 = 0;
        *(s32 *)(arg0 + 4) = 0;
        *(s32 *)(arg0 + 8) = 0;
        do {
            *var_v1 = fill;
            var_v0 -= 1;
            var_v1 += 1;
        } while (var_v0 >= 0);
    }
}
