/* identical to func_80098278 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK gPadPorts;

/**
 * Identifies which of the two direct-connected pad ports a work pointer belongs to: returns 0x10 for
 * port 0, 0x20 for port 1, and 0xFF when the pointer is neither.
 */
s32 padReadPort(s32 portWork) {
    M2C_UNK *port;
    s32 portIndex;
    s32 portId;
    s32 result;

    portIndex = 0;
    portId = 0x10;
    port = &gPadPorts;
loop_1:
    if (portWork == port)
    {
      result = portId;
    }
    else
    {
        portId += 0x10;
        portIndex += 1;
        port += 60;
        if (portIndex >= 2)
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
