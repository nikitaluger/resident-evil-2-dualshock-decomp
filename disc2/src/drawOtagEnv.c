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

void putSpritePacket(void *arg0, void *arg1);
extern s32 gDrawOtagEnvFmt;
extern void (*g_gpuDebugPrintf)(s32 *arg0, u8 *arg1, void *arg2);
extern u8 gDebugLevel[];

typedef struct {
    char pad0[8];
    void (*sendPrim)(s32 arg0, void *arg1, s32 arg2, s32 arg3);
    char padC[0xC];
    s32 gpuCtx;
} GpuJumpTable;
extern GpuJumpTable *gGpuJumpTable;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
} Block;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Tail;

typedef struct {
    char pad0[0x1C];
    s32 packet;
} SpriteWork;

/**
 * Draws an ordering-tag envelope: debug-prints the packet address, builds a
 * sprite packet, updates the draw command word, sends the primitive to the GPU
 * jump table, and copies the sprite block to the debug trace buffer.
 */
void drawOtagEnv(s32 drawCmd, SpriteWork *sprite) {
    u8 *dbgPtr;
    void *packetStart;
    Block *src;
    Block *dst;

    dbgPtr = &gDebugLevel[0];
    if (*dbgPtr >= 2) {
        g_gpuDebugPrintf(&gDrawOtagEnvFmt, (u8 *)drawCmd, sprite);
    }
    packetStart = &sprite->packet;
    putSpritePacket(packetStart, sprite);
    sprite->packet = (sprite->packet & 0xFF000000) | (drawCmd & 0xFFFFFF);
    gGpuJumpTable->sendPrim(gGpuJumpTable->gpuCtx, packetStart, 0x40, 0);
    dbgPtr += 0xE;
    dst = (Block *)dbgPtr;
    src = (Block *)sprite;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != (Block *)sprite + 5);
    *(Tail *)dst = *(Tail *)src;
}
