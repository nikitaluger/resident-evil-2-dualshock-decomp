/* identical to func_8002A490 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8002959C (matched), with its names changed by decompdecomp */
u32 func_80029614(u32 arg0, u32 arg1, u32 *arg2, u32 arg3);

u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 *seq_ptr;
    u32 f_num;

    seq_ptr = (u32 *)arg2 + arg0[0x14C];
    f_num = *seq_ptr & 0xFFFF;
    if ((arg3 & 0xFFFF0000) != 0) {
        *(u32 **)(arg0 + 0x178) = seq_ptr = (u32 *)(arg2 + (*seq_ptr >> 16)) + (s32)(f_num - arg0[0x14D] - 1);
    } else {
        *(u32 **)(arg0 + 0x178) = seq_ptr = (u32 *)(arg2 + (*seq_ptr >> 16)) + arg0[0x14D];
    }
    return func_80029614(arg1, arg2, seq_ptr, arg3);
}
