/* identical to interpolateRotationMatrix in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void orthonormalizeBasis(void *arg0, void *arg1);

/**
 * Interpolates the 3x3 rotation matrix of two 0x20-byte matrices with GTE fixed-point math: dst =
 * from*(0x1000-weight) + to*weight, with weight in 1/4096 units. The resulting basis is then completed
 * and orthonormalized in place; the translation vector at 0x14 is left untouched.
 */
void interpolateRotationMatrix(void *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 invWeight;
    s16 temp[3];
    s16 *pTemp;

    invWeight = 0x1000 - arg3;
    gte_lddp(invWeight);
    gte_ldsv(arg0);
    gte_gpf12();
    gte_lddp(arg3);
    gte_ldsv(arg1);
    gte_gpl12();
    gte_stsv(arg2);
    gte_lddp(invWeight);
    gte_ldsv((u8 *)arg0 + 8);
    gte_gpf12();
    gte_lddp(arg3);
    gte_ldsv((u8 *)arg1 + 8);
    gte_gpl12();
    gte_stsv((u8 *)arg2 + 8);
    temp[0] = *(u16 *)((u8 *)arg0 + 6);
    temp[1] = *(u16 *)((u8 *)arg0 + 0xE);
    temp[2] = *(u16 *)((u8 *)arg0 + 0x10);
    gte_lddp(invWeight);
    pTemp = temp;
    gte_ldsv(pTemp);
    gte_gpf12();
    temp[0] = *(u16 *)((u8 *)arg1 + 6);
    temp[1] = *(u16 *)((u8 *)arg1 + 0xE);
    temp[2] = *(u16 *)((u8 *)arg1 + 0x10);
    gte_lddp(arg3);
    gte_ldsv(pTemp);
    gte_gpl12();
    gte_stsv(pTemp);
    *(u16 *)((u8 *)arg2 + 6) = temp[0];
    *(u16 *)((u8 *)arg2 + 0xE) = temp[1];
    *(u16 *)((u8 *)arg2 + 0x10) = temp[2];
    orthonormalizeBasis(arg2, arg2);
}
