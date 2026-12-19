/* identical to func_8007C324 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8007C5F0(s32 arg0, s16 arg1);
extern s32 *D_800EA208[];
extern s32 D_800EA1E0;
s32 func_8007C5F0(s32 arg0, s16 arg1);

void func_8007C2DC(s16 arg0, s16 arg1) {
    s32 temp_lo;
    u32 temp_a3_2;
    u32 temp_lo_2;
    u32 temp_lo_3;
    u32 var_v0;
    u8 *temp_a3;
    void *temp_s0;
    s32 temp_shift;
    s32 *base;
    u8 byte0;
    u8 byte1;
    u8 byte2;

    temp_shift = arg0 << 0x10;
    base = D_800EA208;
    temp_s0 = (void *)((u32)*(s32 *)((temp_shift >> 0xE) + (s32)base) + arg1 * 0xB0);
    temp_a3 = *(u8 **)temp_s0;
    *(u8 **)temp_s0 = temp_a3 + 1;
    byte0 = *temp_a3;
    *(u8 **)temp_s0 = temp_a3 + 2;
    byte1 = temp_a3[1];
    *(u8 **)temp_s0 = temp_a3 + 3;
    byte2 = temp_a3[2];
    temp_lo = 0x03938700 / (s32)((byte0 << 0x10) | (byte1 << 0x8) | byte2);
    temp_lo_2 = *(s16 *)((u8 *)temp_s0 + 0x50) * temp_lo;
    var_v0 = temp_lo_2 * 0xA;
    temp_a3_2 = ((D_800EA1E0 << 4) - D_800EA1E0) << 2;
    *(s32 *)((u8 *)temp_s0 + 0x94) = temp_lo;
    if ((u32)var_v0 < temp_a3_2) {
        var_v0 = (u32)(D_800EA1E0 * 0x258) / temp_lo_2;
        *(s16 *)((u8 *)temp_s0 + 0x52) = (s16)var_v0;
        *(s16 *)((u8 *)temp_s0 + 0x54) = (s16)var_v0;
    } else {
        *(s16 *)((u8 *)temp_s0 + 0x52) = -1;
        temp_lo_3 = (u32)(*(s16 *)((u8 *)temp_s0 + 0x50) * *(s32 *)((u8 *)temp_s0 + 0x94) * 0xA) / temp_a3_2;
        *(s16 *)((u8 *)temp_s0 + 0x54) = (s16)temp_lo_3;
        if ((u32)(D_800EA1E0 * 0x1E) < (u32)((*(s16 *)((u8 *)temp_s0 + 0x50) * *(s32 *)((u8 *)temp_s0 + 0x94) * 0xA) % temp_a3_2)) {
            *(s16 *)((u8 *)temp_s0 + 0x54) = (s16)(temp_lo_3 + 1);
        }
    }
    *(s32 *)((u8 *)temp_s0 + 0x90) = func_8007C5F0((s32)arg0, arg1);
}
