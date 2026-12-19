/* identical to func_8001E638 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

s32 func_8001CBE8();
extern char D_800D8CA8[];
extern void *D_800DCB88;

void func_8001E638(void) {
    s32 var_a0;
    s8 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;
    void *temp_a0;
    void *temp_a0_2;

    if (M2C_FIELD(D_800DCB88, u8 *, 0xB) != 0) {
        temp_v0 = M2C_FIELD(D_800DCB88, s8 *, 0x1B);
        if ((temp_v0 < 0xA) && (M2C_FIELD(D_800DCB88, u8 *, 0x21) == M2C_FIELD(D_800DCB88, u8 *, 2))) {
            M2C_FIELD(D_800DCB88, s8 *, 0x1B) = (s8) (temp_v0 + 1);
            if (M2C_FIELD(D_800DCB88, s8 *, 0x1B) >= 6) {
              s32 var_a0_1;
                var_a0_1 = (M2C_FIELD(D_800DCB88, u8 *, 0x1C) << 0x18) | (M2C_FIELD(D_800DCB88, u8 *, 0x1E) << 0x10) | ((M2C_FIELD(D_800DCB88, u16 *, 0x3A) * 0x320) / 1000);
              temp_v1 = func_8001CBE8(var_a0_1, M2C_FIELD(D_800DCB88, s16 *, 0x22), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C) & 0xFF;
            } else {
              s32 var_a0_2;
                var_a0_2 = (M2C_FIELD(D_800DCB88, u8 *, 0x1C) << 0x18) | (M2C_FIELD(D_800DCB88, u8 *, 0x1E) << 0x10) | M2C_FIELD(D_800DCB88, u16 *, 0x3A);
              temp_v1 = func_8001CBE8(var_a0_2, M2C_FIELD(D_800DCB88, s16 *, 0x22), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C) & 0xFF;
            }
            if (temp_v1 < 0xFFU) {
                temp_a0 = (temp_v1 * 0x7C) + D_800D8CA8;
                M2C_FIELD(temp_a0, u8 *, 0x1D) = (u8) M2C_FIELD(D_800DCB88, u8 *, 0x1D);
                M2C_FIELD(temp_a0, u8 *, 0x1B) = (u8) M2C_FIELD(D_800DCB88, s8 *, 0x1B);
            }
        }
        if ((u8) M2C_FIELD(D_800DCB88, u8 *, 0x21) >= 0x13U) {
            M2C_FIELD(D_800DCB88, u16 *, 0x3A) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 0x3A) * 0x3D4) / 1000);
            M2C_FIELD(D_800DCB88, s8 *, 0x9) = 0;
        }
        if ((u8) M2C_FIELD(D_800DCB88, u8 *, 0x21) >= 0x15U) {
            M2C_FIELD(D_800DCB88, s16 *, 0xE) = 0;
        }
    } else if (M2C_FIELD(D_800DCB88, u8 *, 0x21) == M2C_FIELD(D_800DCB88, u8 *, 2)) {
        temp_v1_2 = func_8001CBE8((M2C_FIELD(D_800DCB88, u8 *, 0x1C) << 0x18) | (M2C_FIELD(D_800DCB88, u8 *, 0x1E) << 0x10) | M2C_FIELD(D_800DCB88, u16 *, 0x3A), M2C_FIELD(D_800DCB88, s16 *, 0x22), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C) & 0xFF;
        if (temp_v1_2 < 0xFFU) {
            temp_a0 = (temp_v1_2 * 0x7C) + D_800D8CA8;
            M2C_FIELD(temp_a0, u8 *, 0x1D) = (u8) M2C_FIELD(D_800DCB88, u8 *, 0x1D);
            M2C_FIELD(temp_a0, u8 *, 0x1B) = (u8) M2C_FIELD(D_800DCB88, s8 *, 0x1B);
        }
    }
}
