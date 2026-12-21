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

M2C_UNK spuTransferStatus(s32);                         /* extern */
extern s32 gSpuTransferStatus0;
extern s32 gSpuTransferStatus1;
extern s32 gSpuTransferStatus2;

/**
 * Tests the three SPU transfer events by calling the BIOS TestEvent wrapper spuTransferStatus on each
 * handle and discarding the results; it runs at the start of a memory-card transfer retry so any
 * pending SPU transfer state is sampled before the retry loop.
 */
void testSpuTransferEvents(void) {
    spuTransferStatus(gSpuTransferStatus0);
    spuTransferStatus(gSpuTransferStatus1);
    spuTransferStatus(gSpuTransferStatus2);
}
