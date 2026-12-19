/* identical to func_80054634 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8005460C(u32 arg0, u16 *arg1, s32 arg2) {
    switch (arg0) {
    case 0:
        *arg1 = *arg1 + arg2;
        break;
    case 1:
        *arg1 = *arg1 - arg2;
        break;
    case 2:
        *arg1 = *(s16 *)arg1 * arg2;
        break;
    case 3:
        *arg1 = *(s16 *)arg1 / arg2;
        break;
    case 4:
        *arg1 = *(s16 *)arg1 % arg2;
        break;
    case 5:
        *arg1 = *arg1 | arg2;
        break;
    case 6:
        *arg1 = *arg1 & arg2;
        break;
    case 7:
        *arg1 = *arg1 ^ arg2;
        break;
    case 8:
        *arg1 = ~*arg1;
        break;
    case 9:
        *arg1 = *arg1 << arg2;
        break;
    case 10:
        *arg1 = (s32)*arg1 >> arg2;
        break;
    case 11:
        *arg1 = *(s16 *)arg1 >> arg2;
        break;
    }
}
