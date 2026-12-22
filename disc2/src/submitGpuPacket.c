/* identical to func_80090940 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gGpuJumpTable;

/**
 * Waits for the GPU/CD DMA to go idle, then pushes a GPU packet's payload to the GP0 data port: the
 * top byte of the packet tag is the word count and the words at packet+4 are the command and its
 * parameters.
 */
void submitGpuPacket(void *packet) {
    u8 wordCount;

    wordCount = M2C_FIELD(packet, u8 *, 3);
    M2C_FIELD(gGpuJumpTable, M2C_UNK (**)(M2C_UNK), 0x3C)(0);
    M2C_FIELD(gGpuJumpTable, M2C_UNK (**)(void *, u8), 0x14)(packet + 4, wordCount);
}
