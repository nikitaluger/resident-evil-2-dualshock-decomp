/* identical to func_80062C4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);

void func_80062C24(void *arg0, s32 arg1, s32 arg2) {
    if (*(u8 *)((s8 *)arg0 + 7) == 0) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        *(s32 *)((s8 *)arg0 + 0x14C) = 0xF0109;
    }
    if (advanceAnimationFrame(arg0, arg1, arg2, 0x10100) != 0) {
        *(s32 *)((s8 *)arg0 + 4) = 1;
        *(s8 *)((s8 *)arg0 + 0x22A) = 0x1E;
        *(u8 *)((s8 *)arg0 + 0x1C0) &= 0xED;
    }
}
