/* identical to func_80055BA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * SCE script opcode handler: reads three 16-bit immediates from the script stream and stores them as
 * the X/Y/Z translation of the task's work object pose (32-bit fields at 0x38/0x3C/0x40), then
 * advances the stream and returns 1.
 */
s32 sceSetWorkPos(void *sceTask) {
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 *scriptPtr;
    void *workObj;

    scriptPtr = M2C_FIELD(sceTask, u8 **, 0x1C);
    workObj = M2C_FIELD(sceTask, void **, 0x154);
    posX = M2C_FIELD(scriptPtr, s16 *, 2);
    posY = M2C_FIELD(scriptPtr, s16 *, 4);
    posZ = M2C_FIELD(scriptPtr, s16 *, 6);
    scriptPtr += 8;
    M2C_FIELD(workObj, s32 *, 0x38) = posX;
    M2C_FIELD(workObj, s32 *, 0x3C) = posY;
    M2C_FIELD(workObj, s32 *, 0x40) = posZ;
    M2C_FIELD(sceTask, u8 **, 0x1C) = scriptPtr;
    return 1;
}
