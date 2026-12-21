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

extern s32 gRcntChannelTable;

/**
 * Psy-Q SetRCnt: selects root counter channel (spec & 0xFFFF), clears its mode, writes the target,
 * then programs the mode register from flags (sync mode, clock source, IRQ enables). Returns 0 if the
 * channel is out of range (>= 3), 1 otherwise.
 */
s32 SetRCnt(s32 spec, s16 target, s32 flags) {
    s16 mode;
    s32 ch;
    void *regs;

    ch = spec & 0xFFFF;
    mode = 0x48;
    if (ch >= 3) {
        return 0;
    }
    regs = (ch * 0x10) + gRcntChannelTable;
    (*(volatile s16 *)((s8 *)regs + 4)) = 0;
    (*(volatile s16 *)((s8 *)regs + 8)) = target;
    if ((u32) ch < 2U) {
        if (flags & 0x10) {
            mode = 0x49;
        }
        if (!(flags & 1)) {
            mode |= 0x100;
        }
    } else {
        if (ch == 2) {
            if (!(flags & 1)) {
                mode = 0x248;
            }
        }
    }
    if ((flags & 0x1000) != 0) {
        mode |= 0x10;
    }
    (*(s16 *)((s8 *)((ch * 0x10) + gRcntChannelTable) + 4)) = mode;
    return 1;
}
