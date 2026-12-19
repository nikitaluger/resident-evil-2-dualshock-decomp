/* identical to func_80040D68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80040D40(void *arg0) {
    s32 temp_a3;
    s32 temp_t2;
    s32 temp_7ac;
    void *var_t1;

    temp_a3 = M2C_FIELD(arg0, s32 *, 0x198);
    var_t1 = temp_a3 + 0xD70;
    temp_t2 = temp_a3 + 0x764;
    if (M2C_FIELD(arg0, u8 *, 8) == 0xE) {
        var_t1 = temp_a3 + 0xB6C;
    }
    temp_7ac = temp_a3 + 0x7AC;
    M2C_FIELD(var_t1, s32 *, 0) = 0;
    M2C_FIELD(var_t1, s32 *, 0x74) = temp_7ac;
    M2C_FIELD(var_t1, s32 *, 0x94) = temp_t2;
    M2C_FIELD(var_t1, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(var_t1, s32 *, 0x30) = 0x390;
    M2C_FIELD(var_t1, s32 *, 0x34) = 0;
    M2C_FIELD(var_t1, u8 *, 0x98) = 0xFF;
    M2C_FIELD(var_t1, s32 *, 0xAC) = 0;
    M2C_FIELD(var_t1, s32 *, 0x120) = (s32) (var_t1 + 0x48);
    M2C_FIELD(var_t1, s32 **, 0x140) = var_t1;
    M2C_FIELD(var_t1, s32 *, 0xD8) = 0;
    M2C_FIELD(var_t1, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(var_t1, s32 *, 0xE0) = 0;
    var_t1 += 0x158;
    M2C_FIELD(var_t1, s32 *, 0x74) = temp_7ac;
    M2C_FIELD(var_t1, s32 *, 0x94) = temp_t2;
    M2C_FIELD(var_t1, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(var_t1, s32 *, 0x30) = 0x390;
    M2C_FIELD(var_t1, s32 *, 0x34) = -0xC8;
    M2C_FIELD(var_t1, u8 *, 0x98) = 0xFF;
    M2C_FIELD(var_t1, s32 **, 0x120) = (void *) (var_t1 + 0x48);
    M2C_FIELD(var_t1, s32 **, 0x140) = var_t1;
    M2C_FIELD(var_t1, s32 *, 0xD8) = 0;
    M2C_FIELD(var_t1, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(var_t1, s32 *, 0xE0) = 0;
    var_t1 += 0x158;
    M2C_FIELD(var_t1, s32 *, 0x74) = temp_7ac;
    M2C_FIELD(var_t1, s32 *, 0x94) = temp_t2;
    M2C_FIELD(var_t1, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(var_t1, s32 *, 0x30) = 0x390;
    M2C_FIELD(var_t1, s32 *, 0x34) = 0xC8;
    M2C_FIELD(var_t1, u8 *, 0x98) = 0xFF;
    M2C_FIELD(var_t1, s32 **, 0x120) = (void *) (var_t1 + 0x48);
    M2C_FIELD(var_t1, s32 **, 0x140) = var_t1;
    M2C_FIELD(var_t1, s32 *, 0xD8) = 0;
    M2C_FIELD(var_t1, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(var_t1, s32 *, 0xE0) = 0;
    var_t1 += 0x158;
    M2C_FIELD(var_t1, s32 *, 0x74) = temp_7ac;
    M2C_FIELD(var_t1, s32 *, 0x94) = temp_t2;
    M2C_FIELD(var_t1, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(var_t1, s32 *, 0x30) = 0x390;
    M2C_FIELD(var_t1, s32 *, 0x34) = 0;
    M2C_FIELD(var_t1, u8 *, 0x98) = 0xFF;
    M2C_FIELD(var_t1, s32 **, 0x120) = (void *) (var_t1 + 0x48);
    M2C_FIELD(var_t1, s32 **, 0x140) = var_t1;
    M2C_FIELD(var_t1, s32 *, 0xD8) = 0;
    M2C_FIELD(var_t1, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(var_t1, s32 *, 0xE0) = 0;
    var_t1 += 0x158;
    M2C_FIELD(var_t1, s32 *, 0x74) = temp_7ac;
    M2C_FIELD(var_t1, s32 *, 0x94) = temp_t2;
    M2C_FIELD(var_t1, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(var_t1, s32 *, 0x30) = 0x390;
    M2C_FIELD(var_t1, s32 *, 0x34) = -0xC8;
    M2C_FIELD(var_t1, u8 *, 0x98) = 0xFF;
    M2C_FIELD(var_t1, s32 **, 0x120) = (void *) (var_t1 + 0x48);
    M2C_FIELD(var_t1, s32 **, 0x140) = var_t1;
    M2C_FIELD(var_t1, s32 *, 0xD8) = 0;
    M2C_FIELD(var_t1, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(var_t1, s32 *, 0xE0) = 0;
    var_t1 += 0x158;
    M2C_FIELD(var_t1, s32 *, 0x74) = temp_7ac;
    M2C_FIELD(var_t1, s32 *, 0x94) = temp_t2;
    M2C_FIELD(var_t1, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(var_t1, s32 *, 0x30) = 0x390;
    M2C_FIELD(var_t1, s32 *, 0x34) = 0xC8;
    M2C_FIELD(var_t1, u8 *, 0x98) = 0xFF;
    M2C_FIELD(var_t1, s32 **, 0x120) = (void *) (var_t1 + 0x48);
    M2C_FIELD(var_t1, s32 **, 0x140) = var_t1;
    M2C_FIELD(var_t1, s32 *, 0xD8) = 0;
    M2C_FIELD(var_t1, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(var_t1, s32 *, 0xE0) = 0;
}
