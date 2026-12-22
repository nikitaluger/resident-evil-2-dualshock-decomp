/* identical to func_8005655C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gRoomWork;

/**
 * Updates the high attribute bits of an indexed room-work table entry from the current SCE script
 * command stream and advances the stream pointer.
 */
s32 sceExecUpdateRoomEntryAttr(void *pTask) {
    void *pEntry;
    void *pData;

    pData = M2C_FIELD(pTask, M2C_UNK **, 0x1C);
    pEntry = M2C_FIELD(gRoomWork, s32 *, 0x20) + ((M2C_FIELD(pData, u8 *, 1) + 1) * 0x10);
    M2C_FIELD(pEntry, u16 *, 8) = (u16) ((M2C_FIELD(pEntry, u16 *, 8) & 0x7F) | (M2C_FIELD(pData, u16 *, 2) & 0xFF80));
    M2C_FIELD(pTask, M2C_UNK **, 0x1C) = (void *) (pData + 4);
    return 1;
}
