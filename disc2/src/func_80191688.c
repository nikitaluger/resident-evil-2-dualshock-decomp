/* identical to func_80191670 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8002C1A0(s32, s32, s32, s32);
s32 func_8002C2B0(s32, s32, s32, s32);
u32 func_8002C350(s32);
s32 func_8005BA00(s32, s32);
extern u8 D_80197018[];
extern u8 D_8019705A;

s32 func_80191688(s32 arg0) {
    s32 var_a1;
    u8 *p = (u8 *)&D_80197018;

    if (arg0 == 0) {
        switch (D_8019705A) {
        case 0:
            func_8005BA00(0x04000000, 0);
            func_8002C1A0(0x100, -0x800, 7, 1);
            D_8019705A++;
            /* fallthrough */
        case 1:
            if (func_8002C350(0) != 0) {
                p[0x42]++;
            }
            return 0;
        case 2:
            func_8002C1A0(0x200, 0x80, 7, 1);
            func_8002C2B0(0, 0x1000, 0x101010, 0);
            D_8019705A++;
            goto block_17;
        case 3:
            goto block_17;
        default:
            return 0;
        }
    }
    if (D_8019705A != 0) {
        if (D_8019705A != 1) {
            return 0;
        }
        goto block_17;
    }
    func_8002C1A0(0x200, 0x1800, 7, 1);
    func_8002C2B0(0, 0x200, 0x101010, 0);
    D_8019705A++;
block_17:
    if (func_8002C350(0) == 0) {
        return 0;
    }
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, 0x7FFF, 0xFFFFFF, 0);
    return 1;
}
