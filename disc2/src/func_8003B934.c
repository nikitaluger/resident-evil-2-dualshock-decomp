/* identical to func_8003B918 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80032000(void);
void func_80031FB0(s32 arg0);
void func_80032128(s32 arg0);
s32 func_8003A164(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void func_8005BA00(u32 arg0, s32 arg1);
extern s32 D_800CE2E4;
extern u8 D_800CFBAA;
extern u8 D_800D41EC;
extern u8 D_800D41ED;
extern u8 D_800D41EF;
extern u8 D_800DFBD2;
extern u8 D_800DFBD3;
extern void *D_800EA1F4;

void func_8003B934(u32 Close_flg) {
    s8 *pCom;

    pCom = (s8 *)D_800EA1F4;
    if (Close_flg != 0) {
        func_8005BA00(0x02070000, 0);
        D_800D41EF = 1;
        while (func_8003A164(0xC, 10, 0xFC, 0x8B) != 0) {
            func_80031FB0(1);
        }
    }
    D_800D41EC = 0;
    D_800D41ED = 0;
    D_800CE2E4 -= 0x53E0;
    D_800CFBAA = M2C_FIELD(pCom, u8 *, 0x2DD);
    D_800DFBD3 = 1;
    D_800DFBD2 = 2;
    func_80032128(0);
    func_80032000();
}
