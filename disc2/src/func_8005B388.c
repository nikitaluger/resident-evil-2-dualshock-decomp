/* identical to func_8005B3B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8007847C();
s32 func_8007F310();
s32 func_8007D250();
s16 func_8007A474(s16 arg0, s32 arg1);
void func_8007EAB0(s16 arg0);
extern s32 D_800CFB2C;
extern u8 D_800D7578[];
extern u8 D_800DBB28;
extern u16 D_800DCB54[];
extern u8 D_800DF2F8;
extern u8 D_800DFA97;
extern u8 D_800D757A[];

void func_8005B388(void) {
    s32 cnt;
    u8 *var_s0;
    s8 *var_s1;
    s8 *base;

    if ((D_800CFB2C & 0x2000) == 0) {
        switch (D_800DBB28) {
        case 0:
            if (D_800D7578[0] >= 6) {
                if (--D_800D7578[0] == 5) {
                    D_800D7578[0] = 0;
                    if (func_8007A474(*(s8 *)(D_800D7578 + 2), 0) != 0) {
                        func_8007EAB0(*(s8 *)(D_800D7578 + 2));
                    }
                }
            }
            if (D_800D7578[8] >= 6) {
                if (--D_800D7578[8] == 5) {
                    D_800D7578[8] = 0;
                    if (func_8007A474(*(s8 *)(D_800D7578 + 10), 0) != 0) {
                        func_8007EAB0(*(s8 *)(D_800D7578 + 10));
                    }
                }
            }
            if (D_800D7578[16] >= 6) {
                if (--D_800D7578[16] == 5) {
                    D_800D7578[16] = 0;
                    if (func_8007A474(*(s8 *)(D_800D7578 + 18), 0) != 0) {
                        func_8007EAB0(*(s8 *)(D_800D7578 + 18));
                    }
                }
            }
            break;
        case 1:
            D_800DFA97--;
            if (D_800DF2F8 == 0x18) {
                D_800DCB54[0] = (u16)(D_800DCB54[0] * 98 / 100);
                D_800DCB54[1] = (u16)(D_800DCB54[1] * 98 / 100);
                func_8007D250((s16)D_800DCB54[0], (s16)D_800DCB54[1]);
            }
            if (D_800DFA97 == 1) {
                cnt = 3;
                base = D_800D757A;
                var_s1 = base + 0x18;
                var_s0 = base + 0x16;
                do {
                    var_s1 -= 8;
                    var_s0 -= 8;
                    cnt--;
                    if (*var_s0 != 0) {
                        *var_s0 = 0;
                        if (func_8007A474(*var_s1, 0) != 0) {
                            func_8007EAB0(*var_s1);
                        }
                    }
                } while (cnt != 0);
                if (D_800DF2F8 == 0x18) {
                    *(u32 *)D_800DCB54 = 0x7F007F;
                    func_8007D250((s16)D_800DCB54[0], (s16)D_800DCB54[1]);
                }
                D_800DBB28 = 2;
            }
            break;
        case 2:
            func_8007F310(0);
            while (func_8007847C(3) == -1) {
            }
            D_800DFA97 = 0;
            D_800DBB28 = 0;
            break;
        }
    }
}
