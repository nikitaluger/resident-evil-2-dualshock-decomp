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

M2C_UNK setEspSlotsByIdTypeMat(u8, u8, u8, s32);             /* extern */
s32 sceGetWorkMatrix(s8, s8);                          /* extern */

/* Executes an SCE effect command that sets ESP slots by id/type/material: reads the data pointer at task+0x1C, passes data bytes 1-5 plus a resolved work matrix to setEspSlotsByIdTypeMat, then advances task+0x1C by 6 bytes. */ s32 sceExecEspCommandSetSlots(void *task) {
    void *data;

    data = M2C_FIELD(task, M2C_UNK **, 0x1C);
    setEspSlotsByIdTypeMat(M2C_FIELD(data, u8 *, 1), M2C_FIELD(data, u8 *, 2), M2C_FIELD(data, u8 *, 3), sceGetWorkMatrix(M2C_FIELD(data, s8 *, 4), M2C_FIELD(data, s8 *, 5)));
    M2C_FIELD(task, M2C_UNK **, 0x1C) = (void *) (data + 6);
    return 1;
}
