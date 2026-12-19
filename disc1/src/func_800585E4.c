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

s32 findItemSlotById();
s32 removeInventoryItem();
extern char D_800D4A3C[];
extern char D_800D4A3D[];
extern char gItemSlotSize[];

s32 func_800585E4(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = findItemSlotById(M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x1C), u8 *, 1));
    if (temp_v0 >= 0) {
        *(D_800D4A3C + temp_v0 * 4) = 0;
        *(D_800D4A3D + temp_v0 * 4) = 0;
        *(gItemSlotSize + temp_v0 * 4) = 0;
    }
    removeInventoryItem();
    M2C_FIELD(arg0, s32 **, 0x1C) = (void *) ((s8 *) M2C_FIELD(arg0, s32 **, 0x1C) + 2);
    return 1;
}


