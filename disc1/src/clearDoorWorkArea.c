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

extern M2C_UNK *gDoorWorkBase;
extern M2C_UNK gDoorWorkArea;

/* Clears the door transition work area (16 bytes at +4 of gDoorWorkArea) and records its base pointer in gDoorWorkBase; called by initDoorTransitionScene. */ void clearDoorWorkArea(void) {
    s16 nextI;
    s16 loopI;
    s32 calcOff;
    void *workPtr;
    s8 *workBase;

    workBase = (s8 *) &gDoorWorkArea;
    loopI = 0;
    __repair_rows: {
        calcOff = loopI << 0x10;
        nextI = loopI + 1;
        loopI = nextI;
        workPtr = workBase + (calcOff >> 0xE);
        M2C_FIELD(workPtr, s16 *, 4) = 0;
        M2C_FIELD(workPtr, s16 *, 6) = 0;
    }
if (nextI < 4) goto __repair_rows;
    gDoorWorkBase = workBase;
}



