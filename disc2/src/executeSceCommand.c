/* identical to func_800551C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 *gSceAotTable[];
extern void *gCurSceAot;
extern void (*gSceAotHandlers[])(void *);

/* Executes one SCE script command: looks up its argument block, sets gCurSceAot,
 * dispatches the command id through the SCE handler jump table with a pointer to
 * the argument data, then advances the SCE command pointer by 2. Returns 1. */
s32 executeSceCommand(void *pSceObj) {
    s8 *pArgBlock;
    s8 *pAotBlock;

    pAotBlock = (s8 *)gSceAotTable[(*(u8 *)((s8 *)(*(u8 **)((s8 *)pSceObj + 0x1C)) + 1))];
    gCurSceAot = pAotBlock;
    pArgBlock = pAotBlock + 0x14;
    if (((*(u8 *)((s8 *)pAotBlock + 1)) & 0x80) == 0) {
        pArgBlock = pAotBlock + 0xC;
    }
    gSceAotHandlers[(*(u8 *)((s8 *)pAotBlock + 0))](pArgBlock);
    pAotBlock = (s8 *)(*(u8 **)((s8 *)pSceObj + 0x1C)); pAotBlock += 2; (*(u8 **)((s8 *)pSceObj + 0x1C)) = (u8 *)pAotBlock;
    return 1;
}
