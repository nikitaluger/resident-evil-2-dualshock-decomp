/* identical to func_8001A4A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8001A330 (matched), with its names changed by decompdecomp */
void func_800153F4(void *, s32, s32);
void func_80015E7C(void *, s32, s32, s32);
s32 func_8002A490(void *, s32, s32, s32);

s32 func_8001A3E8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (*(u8 *)((u8 *)arg0 + 0x14C) != arg1) {
        *(u8 *)((u8 *)arg0 + 0x14C) = arg1;
        *(u8 *)((u8 *)arg0 + 0x14D) = 0;
        *(u8 *)((u8 *)arg0 + 0x14E) = arg2;
    }
    func_80015E7C(arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C), 0);
    if (func_8002A490(arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C), (0x1000U / (u32)(arg2 + 1)) | (arg3 << 0x10)) != 0) {
        return 1;
    }
    func_800153F4(arg0, 0, 0);
    return 0;
}
