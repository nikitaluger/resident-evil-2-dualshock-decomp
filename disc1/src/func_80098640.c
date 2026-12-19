extern s32 (*D_800C39A0)(void *);

void func_80098640(u8 *arg0) {
    s32 mode;

    mode = arg0[0x46];
    *(s32 *)(arg0 + 0x4C) += 1;
    if (mode != 0) {
        if (mode == 1) {
            u32 a;
            a = arg0[0x4A];
            if (a >= 2) {
                arg0[0x49] = 2;
                arg0[0x46] = 0xFF;
                return;
            }
            arg0[0x4A] = a + 1;
            return;
        }
        {
            u32 b;
            b = arg0[0x4A];
            if (b < 4) {
                arg0[0x4A] = b + 1;
                return;
            }
        }
        if (arg0[0x49] != 0) {
            D_800C39A0(arg0);
        }
    }
    if (*(u8 *)(*(u32 *)(arg0 + 0x3C)) != 0xF3) {
        ((u8 *)*(u8 **)(arg0 + 0x30))[0] = 0xFF;
        ((u8 *)*(u8 **)(arg0 + 0x30))[1] = 0;
        arg0[0xE8] = 0;
    }
}
