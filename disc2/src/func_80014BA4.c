/* identical to func_80014BA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80014B40(void *, u16, M2C_UNK *, void *); /* extern */
extern void *D_800C3A38;
extern M2C_UNK D_800D4D90;
extern M2C_UNK D_800DCB60;

s32 func_80014BA4(void *arg0) {
    M2C_UNK *var_v0;
    s32 temp_v1_2;
    u16 temp_v1;
    void *temp_a0;
    void *temp_a1;
    s8 *pDwork;

    temp_a1 = M2C_FIELD(arg0, M2C_UNK **, 0x1C);
    pDwork = (s8 *) &D_800D4D90;
    temp_a0 = *((M2C_UNK *)(pDwork + (M2C_FIELD(temp_a1, u8 *, 1) * 4)));
    M2C_FIELD(temp_a0, u8 *, 8) = (u8) M2C_FIELD(temp_a1, u8 *, 2);
    M2C_FIELD(temp_a0, s16 *, 0x10E) = (s16) M2C_FIELD(temp_a1, u8 *, 3);
    M2C_FIELD(temp_a0, s32 *, 0) = (s32) M2C_FIELD(temp_a1, u8 *, 4);
    M2C_FIELD(temp_a0, u16 *, 0x146) = (u16) M2C_FIELD(temp_a1, u8 *, 5);
    temp_v1 = M2C_FIELD(temp_a1, u16 *, 6);
    M2C_FIELD(temp_a0, u16 *, 0x144) = temp_v1;
    M2C_FIELD(temp_a0, s32 *, 0x10) = (s32) M2C_FIELD(temp_a1, s16 *, 8);
    M2C_FIELD(temp_a0, s32 *, 0x38) = (s32) M2C_FIELD(temp_a1, s16 *, 0xA);
    M2C_FIELD(temp_a0, s32 *, 0x3C) = (s32) M2C_FIELD(temp_a1, s16 *, 0xC);
    M2C_FIELD(temp_a0, s32 *, 0x40) = (s32) M2C_FIELD(temp_a1, s16 *, 0xE);
    M2C_FIELD(temp_a0, u16 *, 0x74) = (u16) M2C_FIELD(temp_a1, u16 *, 0x10);
    M2C_FIELD(temp_a0, u16 *, 0x76) = (u16) M2C_FIELD(temp_a1, u16 *, 0x12);
    temp_v1_2 = temp_v1 & 0xFFFF;
    M2C_FIELD(temp_a0, u16 *, 0x78) = (u16) M2C_FIELD(temp_a1, u16 *, 0x14);
    if (temp_v1_2 & 0x10) {
        var_v0 = *(s32 *)(pDwork + ((temp_v1_2 & 0xF) * 4)) + 0x54;
    } else {
        var_v0 = &D_800DCB60;
    }
    M2C_FIELD(temp_a0, M2C_UNK **, 0x80) = var_v0;
    if (temp_v1_2 & 0x800) {
        M2C_FIELD(D_800C3A38, s16 *, 0x248) = 1;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x1C) = (void *) (temp_a1 + 0x16);
    func_80014B40(temp_a0, M2C_FIELD(temp_a0, u16 *, 0x146), pDwork, arg0);
    return 1;
}



