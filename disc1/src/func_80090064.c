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

extern M2C_UNK D_800124F4;
extern void *pGpuJumpTable;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s32);
extern u8 gGpuScreenInfo[];
extern u8 D_800B2703;

u8 func_80090064(s32 arg0) {
    s32 temp_a0;
    s32 var_a0;
    u8 temp_s2;

    temp_s2 = gGpuScreenInfo[3];
    if ((u8) gGpuScreenInfo[2] >= 2U) {
        gGpuPrintf(&D_800124F4, arg0);
    }
    gGpuScreenInfo[3] = arg0;
    temp_a0 = M2C_FIELD(pGpuJumpTable, s32 (**)(M2C_UNK), 0x28)(8);
    temp_a0 |= (gGpuScreenInfo[3] != 0) ? (s32) (0x08000080) : (s32) (0x08000000);
    M2C_FIELD(pGpuJumpTable, M2C_UNK (**)(s32), 0x10)(temp_a0);
    if (gGpuScreenInfo[0] == 2) {
        void *temp_v1;
        temp_v1 = pGpuJumpTable;
        var_a0 = 0x20000504;
        if (D_800B2703 != 0) {
            var_a0 = 0x20000501;
        }
        M2C_FIELD(temp_v1, M2C_UNK (**)(s32), 0x10)(var_a0);
    }
    return temp_s2;
}
