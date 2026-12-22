/* identical to func_80054BE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80054AF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK gSceAotTable;
extern u8 gSceRegisteredPartCount;

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_80054AF4_arg0;

/**
 * Registers an extended SCE part command in the AOT table and advances the command pointer by 32
 * bytes. Increments the registered-part count when the target slot was empty.
 */
s32 sceRegisterPartExtended(void *pRec) {
    void **tableSlot;

    tableSlot = (void **) ((M2C_FIELD((((Rec_func_80054AF4_arg0 *) pRec)->m1C), u8 *, 1) * 4) + (s8 *) &gSceAotTable);
    if (*tableSlot == NULL) {
        gSceRegisteredPartCount += 1;
    }
    *tableSlot = (((Rec_func_80054AF4_arg0 *) pRec)->m1C) + 2;
    (((Rec_func_80054AF4_arg0 *) pRec)->m1C) = (void *) ((((Rec_func_80054AF4_arg0 *) pRec)->m1C) + 32);
    return 1;
}


