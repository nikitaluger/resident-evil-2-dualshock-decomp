/* identical to func_800528E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800CE2DC;
s32 func_8002C920(s32 *arg0, s16 *arg1);

u8 func_800528C0(s32 check_x, s32 check_z, u32 nfloor) {
    register s16 *A0;
    register u32 D0;
    register u32 D1;
    s32 Vec[3];

    A0 = *(s16 **)(D_800CE2DC + 0x34);
    D0 = *A0++;
    A0 += D0 * 6;
    Vec[0] = check_x;
    Vec[2] = check_z;
    while (D0-- > 0U) {
        A0 -= 6;
        D1 = A0[5];
        if ((D1 & 0x80) == 0 && nfloor == (D1 & 0x7F) && func_8002C920(Vec, A0) != 0) {
            return ((u8 *)A0)[8];
        }
    }
    return 0x1D;
}
