/* identical to func_8001D0AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern char D_800D8CA8[];

u8 func_8001D0AC(u8 id, u8 tp, u16 rtn, void *pmat) {
    u32 i;
    s8 *pEsp;

    if (pmat != NULL) {
        for (i = 0; i < 96; i++) {
            pEsp = (s8 *)D_800D8CA8 + i * 0x7C;
            if ((M2C_FIELD(pEsp, u8 *, 0x1C) == id) && (M2C_FIELD(pEsp, u8 *, 0x1E) == tp) && (M2C_FIELD(pEsp, void **, 0x6C) == pmat)) {
                M2C_FIELD(pEsp, u8 *, 0) = (u8)rtn;
            }
        }
    } else {
        for (i = 0; i < 96; i++) {
            pEsp = (s8 *)D_800D8CA8 + i * 0x7C;
            if ((M2C_FIELD(pEsp, u8 *, 0x1C) == id) && (M2C_FIELD(pEsp, u8 *, 0x1E) == tp)) {
                M2C_FIELD(pEsp, u8 *, 0) = (u8)rtn;
            }
        }
    }
}
