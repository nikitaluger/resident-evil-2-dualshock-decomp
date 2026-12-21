/* identical to func_80062CC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);

void func_80062CA0(void *arg0, s32 arg1, s32 arg2) {
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x14C) = 0x70010;
    }
    if (advanceAnimationFrame(arg0, arg1, arg2, 0x200) != 0) {
        *(s16 *)((u8 *)arg0 + 6) = 1;
    }
}
