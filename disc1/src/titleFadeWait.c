s32 func_8002C1A0(s32, s32, s32, s32);
s32 func_8002C2B0(s32, s32, s32, s32);
u32 func_8002C350(s32);
s32 stageSoundEffect(s32, s32);
extern u8 gTitleWork[];
extern u8 D_80197042;

s32 titleFadeWait(s32 arg0) {
    s32 var_a1;
    u8 *p = (u8 *)&gTitleWork;

    if (arg0 == 0) {
        switch (D_80197042) {
        case 0:
            stageSoundEffect(0x04000000, 0);
            func_8002C1A0(0x100, -0x800, 7, 1);
            D_80197042++;
            /* fallthrough */
        case 1:
            if (func_8002C350(0) != 0) {
                p[0x42]++;
            }
            return 0;
        case 2:
            func_8002C1A0(0x200, 0x80, 7, 1);
            func_8002C2B0(0, 0x1000, 0x101010, 0);
            D_80197042++;
            goto block_17;
        case 3:
            goto block_17;
        default:
            return 0;
        }
    }
    if (D_80197042 != 0) {
        if (D_80197042 != 1) {
            return 0;
        }
        goto block_17;
    }
    func_8002C1A0(0x200, 0x1800, 7, 1);
    func_8002C2B0(0, 0x200, 0x101010, 0);
    D_80197042++;
block_17:
    if (func_8002C350(0) == 0) {
        return 0;
    }
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, 0x7FFF, 0xFFFFFF, 0);
    return 1;
}
