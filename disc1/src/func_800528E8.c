extern u8 *pRoom;
s32 func_8002C904(s32 *arg0, s16 *arg1);

u8 func_800528E8(s32 check_x, s32 check_z, u32 nfloor) {
    register s16 *A0;
    register u32 D0;
    register u32 D1;
    s32 Vec[3];

    A0 = *(s16 **)(pRoom + 0x34);
    D0 = *A0++;
    A0 += D0 * 6;
    Vec[0] = check_x;
    Vec[2] = check_z;
    while (D0-- > 0U) {
        A0 -= 6;
        D1 = A0[5];
        if ((D1 & 0x80) == 0 && nfloor == (D1 & 0x7F) && func_8002C904(Vec, A0) != 0) {
            return ((u8 *)A0)[8];
        }
    }
    return 0x1D;
}
