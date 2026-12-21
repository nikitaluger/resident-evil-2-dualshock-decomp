void orthonormalizeMatrix(void *mat0, void *mat1);

/**
 * Interpolates two 0x20-byte matrices (a 3x3 rotation block followed by a 3x1
 * translation) with GTE fixed-point math: dst = from*(0x1000-weight) + to*weight,
 * where weight is in 1/4096 units. The interpolated rotation part of dst is then
 * orthonormalized in place.
 */
void interpolateMatrix(void *from, void *to, void *dst, s32 weight) {
    s32 invWeight;
    s16 vec[3];
    s16 *vecPtr;

    invWeight = 0x1000 - weight;
    gte_lddp(invWeight);
    gte_ldsv(from);
    gte_gpf12();
    gte_lddp(weight);
    gte_ldsv(to);
    gte_gpl12();
    gte_stsv(dst);
    gte_lddp(invWeight);
    gte_ldsv((u8 *)from + 8);
    gte_gpf12();
    gte_lddp(weight);
    gte_ldsv((u8 *)to + 8);
    gte_gpl12();
    gte_stsv((u8 *)dst + 8);
    vec[0] = *(u16 *)((u8 *)from + 6);
    vec[1] = *(u16 *)((u8 *)from + 0xE);
    vec[2] = *(u16 *)((u8 *)from + 0x10);
    gte_lddp(invWeight);
    vecPtr = vec;
    gte_ldsv(vecPtr);
    gte_gpf12();
    vec[0] = *(u16 *)((u8 *)to + 6);
    vec[1] = *(u16 *)((u8 *)to + 0xE);
    vec[2] = *(u16 *)((u8 *)to + 0x10);
    gte_lddp(weight);
    gte_ldsv(vecPtr);
    gte_gpl12();
    gte_stsv(vecPtr);
    *(u16 *)((u8 *)dst + 6) = vec[0];
    *(u16 *)((u8 *)dst + 0xE) = vec[1];
    *(u16 *)((u8 *)dst + 0x10) = vec[2];
    orthonormalizeMatrix(dst, dst);
    vec[0] = *(s32 *)((u8 *)from + 0x14);
    vec[1] = *(s32 *)((u8 *)from + 0x18);
    vec[2] = *(s32 *)((u8 *)from + 0x1C);
    gte_lddp(invWeight);
    gte_ldsv(vecPtr);
    gte_gpf12();
    vec[0] = *(s32 *)((u8 *)to + 0x14);
    vec[1] = *(s32 *)((u8 *)to + 0x18);
    vec[2] = *(s32 *)((u8 *)to + 0x1C);
    gte_lddp(weight);
    gte_ldsv(vecPtr);
    gte_gpl12();
    gte_stsv(vecPtr);
    *(s32 *)((u8 *)dst + 0x14) = vec[0];
    *(s32 *)((u8 *)dst + 0x18) = vec[1];
    *(s32 *)((u8 *)dst + 0x1C) = vec[2];
}
