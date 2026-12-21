/* identical to func_80096D50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800975B8(void *arg0);
void padActPrepareCmd4C(void *arg0, u8 arg1);
void padActPrepareCmd47(void *arg0, u8 arg1);

void padCmdModeDispatch(u8 *arg0) {
    u8 temp_v1;

    temp_v1 = arg0[0x46];
    switch (temp_v1) {
    case 2:
        func_800975B8(arg0);
        break;
    case 3:
        padActPrepareCmd4C(arg0, (s8)arg0[0xE4]);
        break;
    case 4:
        padActPrepareCmd47(arg0, (s8)arg0[0x47]);
        break;
    }
}
