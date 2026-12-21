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

extern M2C_UNK padPorts;

/**
 * Maps a pad port work area pointer to its port id: 0x10 for the first port and 0x20 for the second,
 * or 0xFF when the pointer is not a port base. Installed as a pad driver callback by padInitDirect.
 */
s32 padGetPortId(s32 portPtr) {
    M2C_UNK *scan;
    s32 index;
    s32 portId;
    s32 result;

    index = 0;
    portId = 0x10;
    scan = &padPorts;
loop_1:
    if (portPtr == scan)
    {
      result = portId;
    }
    else
    {
        portId += 0x10;
        index += 1;
        scan += 60;
        if (index >= 2)
        {
            result = 0xFF;
        }
        else
        {
            goto loop_1;
        }
    }
    return result;
}
