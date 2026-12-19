/* identical to func_80030B9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800CFB2C[];
extern u8 D_800A9DD9[];
extern u16 D_8009EC6A[];
extern u16 D_8009EB68[];
extern u16 D_8009E4F6[];
extern u16 D_8009E3F4[];
extern u8 D_8009E50C[];
extern u8 D_8009DEF8[];

s32 func_80077318(void *, u32);

void *func_80030BB8(s32 arg0) {
    u16 var_v1;
    u32 temp_s0;

    temp_s0 = D_800A9DD9[(arg0 & 0xFF) * 8];
    if ((*(s32 *)D_800CFB2C & 0x840) == 0x40) {
        if ((temp_s0 != 0) && (func_80077318(D_800CFB2C + 0x4D78, temp_s0) != 0)) {
            return D_8009E50C + D_8009EC6A[temp_s0];
        }
        return D_8009E50C + D_8009EB68[arg0 & 0xFF];
    }
    if ((temp_s0 != 0) && (func_80077318(D_800CFB2C + 0x4D78, temp_s0) != 0)) {
        var_v1 = D_8009E4F6[temp_s0];
    } else {
        var_v1 = D_8009E3F4[arg0 & 0xFF];
    }
    return D_8009DEF8 + var_v1;
}
