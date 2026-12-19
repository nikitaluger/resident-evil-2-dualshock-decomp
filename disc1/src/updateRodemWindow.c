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

s32 func_8003A148(u32 X, u32 Y, u32 W, u32 H);
void func_80039B30(u32 Be_flg, u32 W, u32 H, u32 Col);
void stageSoundEffect(u32 arg0, void *arg1);
extern u8 gRodemTerminalSubstep;
extern u8 D_800D4237;

u32 updateRodemWindow(void) {
    u32 X;
    u32 Y;
    u32 W;
    u32 H;
    u32 Key;

    switch (gRodemTerminalSubstep) {
    case 1:
        stageSoundEffect(0x02060000, NULL);
    case 5:
        D_800D4237 = 0;
        gRodemTerminalSubstep = 5;
        X = func_8003A148(0x30, 0x8E, 0xF7, 0x57);
        if (X != 0) {
            return 1;
        }
        func_80039B30(1, 0xF7, 0x57, 0x80);
        goto Done;
    case 2:
        stageSoundEffect(0x02070000, NULL);
    case 6:
        func_80039B30(0, 0, 0, 0x80);
        X = 0x30;
        Y = 0x8E;
        W = 0xF7;
        H = 0x57;
        D_800D4237 = 1;
        Key = 6;
        goto Move;
    case 3:
        stageSoundEffect(0x02060000, NULL);
    case 7:
        X = 0x10;
        Y = 0x15;
        W = 0xF0;
        H = 0x78;
        D_800D4237 = 0;
        Key = 7;
        goto Move;
    case 4:
        stageSoundEffect(0x02070000, NULL);
    case 8:
        X = 0x10;
        Y = 0x15;
        W = 0xF0;
        H = 0x78;
        D_800D4237 = 1;
        Key = 8;
    Move:
        gRodemTerminalSubstep = Key;
        X = func_8003A148(X, Y, W, H);
        if (X != 0) {
            return 1;
        }
        goto Done;
    default:
    Done:
        gRodemTerminalSubstep = 0;
        return 0;
    }
}
