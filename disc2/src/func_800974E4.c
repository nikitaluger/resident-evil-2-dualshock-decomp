/* identical to func_8009752C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800974E4(u8 *arg0) {
    u32 temp_v1;

    temp_v1 = arg0[0x46];
    switch (temp_v1) {
        case 2:
            arg0[0x36] = 0x44;
            *(u8 **)(arg0 + 0x2C) = arg0 + 0x51;
            arg0[0x35] = temp_v1;
            break;
        case 3:
            arg0[0x36] = 0x4D;
            *(u8 **)(arg0 + 0x2C) = arg0 + 0x5D;
            arg0[0x35] = 6;
            return;
    }
}
