/* identical to func_8001A2A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to SetAnimationAndAdvanceFrame (matched), with its names changed by decompdecomp */
s32 func_8002A490();

s32 func_8001A2A4(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (*(u8 *)((u8 *)arg0 + 0x14C) != arg1) {
        *(u8 *)((u8 *)arg0 + 0x14C) = arg1;
        *(u8 *)((u8 *)arg0 + 0x14D) = 0;
        *(u8 *)((u8 *)arg0 + 0x14E) = arg2;
    }
    return func_8002A490(arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C), (0x1000U / (u32)(arg2 + 1)) | (arg3 << 0x10)) != 0;
}
