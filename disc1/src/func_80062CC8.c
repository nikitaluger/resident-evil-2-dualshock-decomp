s32 updateMotionSequence(void *, s32, s32, s32);

void func_80062CC8(void *arg0, s32 arg1, s32 arg2) {
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x14C) = 0x70010;
    }
    if (updateMotionSequence(arg0, arg1, arg2, 0x200) != 0) {
        *(s16 *)((u8 *)arg0 + 6) = 1;
    }
}
