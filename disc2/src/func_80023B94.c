/* identical to func_80023B94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void *func_8004763C(s32 *arg0, s32 arg1, s32 arg2);
void func_80039498(s32 arg0, s32 arg1);
void func_800395D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8001CBE8(s32 arg0, s16 arg1, void *arg2, void *arg3);
extern void *D_8009DB00;
extern s16 D_800CFDC8;
extern s8 D_800CFDCA;
extern u8 D_800D4B3B[];
extern void *D_800DCB88;

void func_80023B94(void) {
    s32 tvec[3];
    s8 *pl;
    u8 *pDummy;

    tvec[0] = M2C_FIELD(D_800DCB88, s16 *, 0x34);
    tvec[1] = M2C_FIELD(D_800DCB88, s16 *, 0x36);
    tvec[2] = M2C_FIELD(D_800DCB88, s16 *, 0x38);
    pl = (s8 *)func_8004763C(tvec, 0x12C, 5);
    if (pl != 0) {
        if (M2C_FIELD(pl, u8 *, 8) < 0x10) {
            D_800CFDC8 = 0x1518;
            D_800CFDCA = 0x1E;
            func_80039498(8, 0);
            func_800395D4(0xE, 0xB4, 0x3C, 0);
        } else {
            pDummy = D_800D4B3B;
            *pDummy |= 1;
        }
        func_8001CBE8(0x030F2000, M2C_FIELD(D_800DCB88, s16 *, 0x22), &D_8009DB00, (s8 *)D_800DCB88 + 0x34);
    }
}
