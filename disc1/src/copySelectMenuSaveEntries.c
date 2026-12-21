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

M2C_UNK copySelectMenuEntry(void *, void *);              /* extern */
M2C_UNK clearSelectMenuWork();                            /* extern */
extern void *gSelectMenuWork;
extern M2C_UNK loadSaveSlots;

/* Copies save slot entry data into the select menu work area, clearing the work buffers first. */ void copySelectMenuSaveEntries(void) {
    s32 dstOffset;
    u32 entryCount;
    void *workPtr;
    void *srcPtr;

    workPtr = gSelectMenuWork;
    clearSelectMenuWork();
    entryCount = 0;
    srcPtr = (M2C_UNK *)((s8 *)&loadSaveSlots + 0x38);
    dstOffset = 0x128;
    do {
        copySelectMenuEntry(workPtr + dstOffset, srcPtr);
        srcPtr += 0x10;
        entryCount += 1;
        dstOffset += 0x10;
    } while (entryCount < 0x8DU);
    M2C_FIELD(workPtr, s8 *, 3) = 0;
}
