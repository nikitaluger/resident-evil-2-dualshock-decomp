/* adapted from similar verified C in func_801C0854 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

void func_801C07F0(void *);
M2C_UNK func_801C06D4();
extern M2C_UNK func_801C2B90;
extern M2C_UNK D_801C2B0C;
extern M2C_UNK func_801C394C;

void func_801C0854(void *arg0, u32 arg1) {
    s32 temp_v0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, M2C_UNK **, 0x198);
    M2C_FIELD(arg0, s8 *, 0x1C1) = 8;
    M2C_FIELD(arg0, s16 *, 0x1D0) = 0;
    M2C_FIELD(arg0, s16 *, 0x1CC) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C8) = 0;
    M2C_FIELD(arg0, s8 *, 0x1D3) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x1B4) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x1B8) = arg0;
    M2C_FIELD(arg0, s8 *, 0x1C0) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x5FC) = 0x60;
    M2C_FIELD(temp_v1, s16 *, 0x5FE) = 0x60;
    M2C_FIELD(temp_v1, s16 *, 0x600) = 0x200;
    M2C_FIELD(temp_v1, s16 *, 0x5F8) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x5FA) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x602) = 0x138;
    if (M2C_FIELD(arg0, u8 *, 8) == 1) {
        func_801C06D4();
    }
    if (M2C_FIELD(arg0, u8 *, 8) == 0xE) {
        func_801C07F0(arg0);
    }
    var_v0 = arg1 * 4;
    temp_v0 = (var_v0 + arg1) * 4;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) *((M2C_UNK *)((s8 *)&D_801C2B0C + 0x74 + temp_v0));
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) *((M2C_UNK *)((s8 *)&D_801C2B0C + 0x78 + temp_v0));
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) *((M2C_UNK *)((s8 *)&D_801C2B0C + 0x7C + temp_v0));
    M2C_FIELD(arg0, u16 *, 0x74) = *(u16 *)((s8 *)&D_801C2B0C + 0x80 + temp_v0);
    M2C_FIELD(arg0, u16 *, 0x76) = *(u16 *)((s8 *)&D_801C2B0C + 0x82 + temp_v0);
    M2C_FIELD(arg0, u16 *, 0x78) = *(u16 *)((s8 *)&func_801C2B90 + temp_v0);
    M2C_FIELD(arg0, s8 *, 4) = arg1;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s8 *, 6) = 0;
    switch (arg1) {
        case 0:
            var_v0_2 = 0x800;
            break;
        case 1:
            var_v0_2 = 0x400;
            break;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
            M2C_FIELD(arg0, s32 *, 0x1F4) = 0;
            goto done3;
        case 3:
            var_v0_2 = 0xC00;
            break;
        default:
            var_v0_2 = 0xC00;
            var_v0_3 = arg1 * 2;
            goto end;
    }
    M2C_FIELD(arg0, s32 *, 0x1F0) = var_v0_2;
    M2C_FIELD(arg0, s32 *, 0x1F4) = var_v0_2;
done3:
    var_v0_3 = arg1 * 2;
end:
    M2C_FIELD(arg0, s16 *, 0x146) = 0;
    M2C_FIELD(arg0, u16 *, 0x15E) = *(u16 *)((s8 *)&func_801C394C + 0x124 + var_v0_3);
    M2C_FIELD(arg0, s32 *, 0x14C) = 0;
}
