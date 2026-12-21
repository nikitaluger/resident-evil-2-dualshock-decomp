/* identical to func_80022EBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 randByte();
M2C_UNK spawnEsp(s32 arg0, s16 arg1, s32 arg2, void *arg3);
extern void *gEspWork;

/**
 * Updates an ESP spark-burst emitter: initializes its timer/state, then each tick spawns three
 * randomized spark effects, scales the burst size down late in the timer, and clears itself when done.
 */
void updateEspSparkBurstEmitter(void) {
    u8 baseType;
    u32 effectCode;
    u32 effectCode2;
    u32 effectCode3;
    u8 *self;
    s16 dir;

    baseType = M2C_FIELD(gEspWork, u8 *, 0x1E) & 0xF8;
    if (M2C_FIELD(gEspWork, u8 *, 2) != 0) {
        if (M2C_FIELD(gEspWork, u8 *, 2) != 1) {
            return;
        }
    } else {
        M2C_FIELD(gEspWork, u16 *, 0x18) = 0x8002;
        M2C_FIELD(gEspWork, u8 *, 2) = 1;
        M2C_FIELD(gEspWork, u8 *, 3) = 0x5A;
    }
    if (M2C_FIELD(gEspWork, u8 *, 3) != 0) {
        effectCode = 0x26000000 | ((randByte() % 3 + baseType) << 16) | (M2C_FIELD(gEspWork, u16 *, 0x3A));
        dir = (s16)(M2C_FIELD(gEspWork, s16 *, 0x22) + (randByte() % 30) * 400);
        spawnEsp(effectCode, dir, M2C_FIELD(gEspWork, s32 *, 0x6C), (u8 *)gEspWork + 0x2C);
        effectCode2 = 0x26000000 | ((randByte() % 3 + baseType) << 16) | (M2C_FIELD(gEspWork, u16 *, 0x3A));
        dir = (s16)(M2C_FIELD(gEspWork, s16 *, 0x22) + (randByte() % 30) * 400);
        spawnEsp(effectCode2, dir, M2C_FIELD(gEspWork, s32 *, 0x6C), (u8 *)gEspWork + 0x2C);
        effectCode3 = 0x26000000 | ((randByte() % 3 + baseType) << 16) | (M2C_FIELD(gEspWork, u16 *, 0x3A));
        dir = (s16)(M2C_FIELD(gEspWork, s16 *, 0x22) + (randByte() % 30) * 400);
        spawnEsp(effectCode3, dir, M2C_FIELD(gEspWork, s32 *, 0x6C), (u8 *)gEspWork + 0x2C);
        if (M2C_FIELD(gEspWork, u8 *, 3) < 0x41) {
            M2C_FIELD(gEspWork, u16 *, 0x3A) = (M2C_FIELD(gEspWork, u16 *, 0x3A) * 0x3BB) / 1000;
        }
        M2C_FIELD(gEspWork, u8 *, 3)--;
    } else {
        self = (u8 *)gEspWork;
        M2C_FIELD(self, s8 *, 1) = 0;
        M2C_FIELD(self, s8 *, 0) = 0;
        M2C_FIELD(self, s16 *, 0x18) = 0;
    }
}
