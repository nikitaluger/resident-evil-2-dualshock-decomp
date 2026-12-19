/* identical to func_8003F658 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8002959C(void *, s32, s32, s32);
void func_8005BA00(s32, void *);

void func_8003F674(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1 = *(u8 *)((u8 *)arg0 + 6);

    switch (temp_v1) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x14C) = 0x30005;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s32 *)((u8 *)arg0 + 0x144) = 0;
        *(s16 *)((u8 *)arg0 + 0x148) = 0;
        *(u8 *)((u8 *)arg0 + 0x1D3) |= 0x80;
        if (*(u8 *)((u8 *)arg0 + 5) == 0) {
            func_8005BA00(0x4000001, (u8 *)arg0 + 0x38);
        } else {
            func_8005BA00(0x4010001, (u8 *)arg0 + 0x38);
        }
        *(u8 *)((u8 *)arg0 + 0x1C0) |= 0x12;
        *(s32 *)arg0 &= ~4;
        /* fall through */
    case 1:
        *(u8 *)((u8 *)arg0 + 6) += func_8002959C(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 1;
        *(u8 *)((u8 *)arg0 + 0x1D3) = 0;
        *(u8 *)((u8 *)arg0 + 0x1C0) &= 0xED;
        *(u16 *)((u8 *)arg0 + 0x154) |= 2;
        break;
    }
}
