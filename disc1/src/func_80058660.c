/* identical to func_80058638 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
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

s32 func_80058660(void *arg0) {
    s32 temp_a0;
    s32 temp_v0;
    s8 temp_v0_2;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 **, 0x1C);
    M2C_FIELD(arg0, s32 **, 0x1C) = (void *) (temp_s0 + 3);
    temp_v0 = findItemSlotById(M2C_FIELD(temp_s0, u8 *, 1));
    temp_a0 = temp_v0 * 4;
    if (temp_v0 >= 0) {
        temp_v0_2 = *(D_800D4A3D + temp_a0) - M2C_FIELD(temp_s0, u8 *, 2);
        *(D_800D4A3D + temp_a0) = temp_v0_2;
        if (!(temp_v0_2 & 0xFF)) {
            *(D_800D4A3C + temp_a0) = 0;
            *(D_800D4A3D + temp_a0) = 0;
            *(gItemSlotSize + temp_a0) = 0;
        }
        removeInventoryItem(temp_a0);
    }
    return 1;
}
