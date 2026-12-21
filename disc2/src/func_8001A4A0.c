/* identical to func_8001A4A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to SetAnimAndApplyMotion (matched), with its names changed by decompdecomp */
void moveActorByVelocity(void *, s32, s32);
void evalActorMotion(void *, s32, s32, s32);
s32 func_8002A490(void *, s32, s32, s32);

s32 func_8001A4A0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (*(u8 *)((u8 *)arg0 + 0x14C) != arg1) {
        *(u8 *)((u8 *)arg0 + 0x14C) = arg1;
        *(u8 *)((u8 *)arg0 + 0x14D) = 0;
        *(u8 *)((u8 *)arg0 + 0x14E) = arg2;
    }
    evalActorMotion(arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C), 0);
    if (func_8002A490(arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C), (0x1000U / (u32)(arg2 + 1)) | (arg3 << 0x10)) != 0) {
        return 1;
    }
    moveActorByVelocity(arg0, 0, 0);
    return 0;
}
