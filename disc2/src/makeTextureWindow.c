/* identical to func_800919E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 makeTextureWindow(u8 *arg0) {
    u32 sp0[4];
    u32 temp_a1;
    s32 temp_a2;
    u32 temp_inner;
    s32 temp_v1;
    u32 temp_v0;

    if (arg0 != NULL) {
        temp_a1 = (u8)arg0[0] >> 3;
        sp0[0] = temp_a1;
        temp_a2 = (-(s32)*(s16 *)(arg0 + 4) & 0xFF) >> 3;
        sp0[2] = temp_a2;
        temp_v0 = (u8)arg0[2] >> 3;
        sp0[1] = temp_v0;
        temp_v1 = (-(s32)*(s16 *)(arg0 + 6) & 0xFF) >> 3;
        sp0[3] = temp_v1;
        return (temp_v0 << 0xF) | (temp_inner = (temp_a1 << 0xA) | 0xE2000000) | (temp_v1 << 5) | temp_a2;
    }
    return 0;
}
