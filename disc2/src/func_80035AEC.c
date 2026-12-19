/* identical to func_80035AD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80035AEC(u8 *arg0, u16 *arg1, u32 arg2) {
    switch (arg2) {
        case 0:
            *arg1 = arg0[3] << 4;
            break;
        case 1:
            *arg1 = (arg0[1] / arg0[2]) << 4;
            if (arg0[1] != arg0[3] * arg0[2] - 1) {
                arg0[1]++;
            }
            break;
        case 2:
            *arg1 = (arg0[1] / arg0[2]) << 4;
            if (++arg0[1] == arg0[3] * arg0[2]) {
                arg0[1] = 0;
            }
            break;
        case 3:
            *arg1 = (arg0[1] / arg0[2]) << 4;
            if (++arg0[1] == arg0[3] * arg0[2]) {
                arg0[1] -= arg0[2];
                arg0[0] = 0x84;
            }
            break;
        case 4:
            arg0[1]--;
            *arg1 = (arg0[1] / arg0[2]) << 4;
            if (arg0[1] == 0) {
                arg0[1] += arg0[2];
                arg0[0] = 0x83;
            }
            break;
    }
}
