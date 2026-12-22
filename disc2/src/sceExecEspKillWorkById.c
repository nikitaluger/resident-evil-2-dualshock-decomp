/* identical to func_80058D64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* draft from the matched look-alike func_800568E8 (100% similar), tried by autopilot */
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

M2C_UNK espWorkKillById(u8);                          /* extern */

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_800568E8_arg0;

/* ESP script opcode: reads the work id from the cursor byte and kills that ESP work item, then advances the cursor past the two-byte opcode. Always returns 1. */ s32 sceExecEspKillWorkById(void *pTask) {
    espWorkKillById(M2C_FIELD((((Rec_func_800568E8_arg0 *) pTask)->m1C), u8 *, 1));
    (((Rec_func_800568E8_arg0 *) pTask)->m1C) = (void *) ((((Rec_func_800568E8_arg0 *) pTask)->m1C) + 2);
    return 1;
}
