/* identical to func_8002EF50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8002C83C(void *arg0, s32 arg1);
s32 func_8002D260(void *arg0, void *arg1, s32 arg2, s32 arg3);
void func_8002F2B8(void *arg0, u32 arg1, u32 arg2);
extern u8 D_8009DC5C[][2];
extern u8 D_8009DC7C[];
extern u16 D_8009DC8C[];
extern s32 D_800CE2F0;
extern u8 D_800CE598;

void func_8002EF6C(void *arg0, s32 arg1) {
    u32 i;
    u32 j;
    u32 D0;
    u32 Dx;
    u32 Dz;
    s32 XX;
    s32 ZZ;
    s8 *pP;
    s32 Vec[3];
    u16 *A0;

    D0 = M2C_FIELD(arg0, s16 *, 0x76);
    func_8002D260((void *)M2C_FIELD(arg0, s32 *, 0x1C), (void *)(M2C_FIELD(arg0, s32 *, 0x20) + D_800CE598 * 0x34), M2C_FIELD(arg0, s32 *, 0x7C), arg1);

    D0 = (D0 & 0xFFF) >> 10;
    switch (D0) {
    case 0:
        XX = 0x708;
        Vec[0] = M2C_FIELD(arg0, s32 *, 0x38) + 900;
        ZZ = 0x708;
        Vec[2] = M2C_FIELD(arg0, s32 *, 0x40) + 900;
        break;
    case 1:
        XX = 0x708;
        Vec[0] = M2C_FIELD(arg0, s32 *, 0x38) + 900;
        ZZ = -0x708;
        Vec[2] = M2C_FIELD(arg0, s32 *, 0x40) - 900;
        break;
    case 2:
        XX = -0x708;
        Vec[0] = M2C_FIELD(arg0, s32 *, 0x38) - 900;
        ZZ = -0x708;
        Vec[2] = M2C_FIELD(arg0, s32 *, 0x40) - 900;
        break;
    case 3:
        XX = -0x708;
        Vec[0] = M2C_FIELD(arg0, s32 *, 0x38) - 900;
        ZZ = 0x708;
        Vec[2] = M2C_FIELD(arg0, s32 *, 0x40) + 900;
        break;
    }

    pP = (s8 *)M2C_FIELD(arg0, s32 *, 0x20);
    pP += D_800CE598 * 0x34;
    Dx = D_8009DC5C[M2C_FIELD(arg0, u16 *, 0x10E)][0];
    Dz = D_8009DC5C[M2C_FIELD(arg0, u16 *, 0x10E)][1];
    A0 = (u16 *)((u8 *)D_8009DC8C + D_8009DC7C[M2C_FIELD(arg0, u16 *, 0x10E)] * 2);

    switch (D0) {
    case 0:
    case 2:
        for (i = 0; i < Dz; i++) {
            for (j = 0; j < Dx; j++) {
                if ((*A0 & (0x8000 >> j)) != 0) {
                    if (func_8002C83C(Vec, D_800CE2F0) != 0) {
                        M2C_FIELD(pP, s32 *, 0) |= 0x0C000000;
                    } else {
                        M2C_FIELD(pP, s32 *, 0) &= 0x00FFFFFF;
                    }
                    pP += 0x68;
                }
                Vec[0] += XX;
            }
            A0++;
            Vec[2] += ZZ;
            Vec[0] -= Dx * XX;
        }
        break;
    case 1:
    case 3:
        for (i = 0; i < Dz; i++) {
            for (j = 0; j < Dx; j++) {
                if ((*A0 & (0x8000 >> j)) != 0) {
                    if (func_8002C83C(Vec, D_800CE2F0) != 0) {
                        M2C_FIELD(pP, s32 *, 0) |= 0x0C000000;
                    } else {
                        M2C_FIELD(pP, s32 *, 0) &= 0x00FFFFFF;
                    }
                    pP += 0x68;
                }
                Vec[2] += ZZ;
            }
            A0++;
            Vec[0] += XX;
            Vec[2] -= Dx * ZZ;
        }
        break;
    }
    func_8002F2B8(arg0, Dx, Dz);
}
