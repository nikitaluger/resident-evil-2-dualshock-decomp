void moveByFacingXZ(void *, s32);
s32 updateMotionSequence(void *, s32, s32, s32);
void requestEnemySoundEffect(s32, void *);

void func_800650A8(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1 = *(u8 *)((u8 *)arg0 + 6);

    switch (temp_v1) {
    case 0:
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x148) = 0;
        *(s32 *)((u8 *)arg0 + 0x14C) = (*(u8 *)((u8 *)arg0 + 5) & 1) + 0x30003;
        *(s32 *)((u8 *)arg0 + 0x144) = (*(u8 *)((u8 *)arg0 + 5) & 1) * 0x190 - 0xC8;
        *(u8 *)((u8 *)arg0 + 0x1D3) |= 0x80;
        *(u8 *)((u8 *)arg0 + 0x1C0) |= 0x12;
        requestEnemySoundEffect(*(u8 *)((u8 *)arg0 + 6) - 1, arg0);
        *(s32 *)arg0 &= ~4;
        /* fall through */
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x14E) != 0) {
            moveByFacingXZ(arg0, 0);
        }
        *(u8 *)((u8 *)arg0 + 6) += updateMotionSequence(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 1;
        *(u8 *)((u8 *)arg0 + 0x1D3) = 0;
        *(u8 *)((u8 *)arg0 + 0x1C0) &= 0xED;
        break;
    }
}
