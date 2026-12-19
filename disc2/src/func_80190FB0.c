/* adapted from similar verified C in func_80190FB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

void func_801915B8(void); /* matched callee */
M2C_UNK func_80031FB0(M2C_UNK);                     /* extern */
M2C_UNK func_80191328();                            /* extern */
M2C_UNK func_8019162C();                            /* extern */
M2C_UNK func_80193424(M2C_UNK);                     /* extern */
extern void *D_800CE2DC;
extern s32 D_800CFB2C;
extern s16 D_800D47D8;
extern u8 D_800D52B8;

typedef struct {
    char pad0[0x2C];
    s32 m2C;
} Rec_func_80190FB0_D_800CE324;
typedef struct {
    char pad0[0x1B4];
    s16 m1B4;
    u16 m1B6;
    u16 m1B8;
    char pad1BA[0x28];
    s16 m1E2;
    char pad1E4[0x5];
    u8 m1E9;
    s16 m1EA;
    char pad1EC[0x1C];
    void *m208;
} Rec_func_80190FB0_func_801936BC;
extern Rec_func_80190FB0_func_801936BC D_801936BC;
typedef struct {
    char pad0[0x4];
    s8 m4;
    s8 m5;
    s8 m6;
    char pad7[0x3];
    u8 mA;
    u8 mB;
    u8 mC;
    char padD[0x19];
    u16 m26;
} Rec_func_80190FB0_temp_s0;

void func_80190FB0(void) {
    u16 temp_v0;
    void *temp_s0;

    temp_s0 = (((Rec_func_80190FB0_D_800CE324 *) D_800CE2DC)->m2C) + (D_800D47D8 * 0x28);
    if (D_800CFB2C & 0x100) {
        if ((u32) (D_801936BC.m1B8 - 6) < 4U) {
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->mA) = 0xFFU;
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->mB) = 0U;
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->mC) = 0U;
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->m26) = 0x4E20U;
        } else if ((u32) (D_801936BC.m1B8 - 0xA) < 0xBU) {
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->mA) = (u8) ((((Rec_func_80190FB0_temp_s0 *) temp_s0)->mA) - 0xC);
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->mB) = (u8) ((((Rec_func_80190FB0_temp_s0 *) temp_s0)->mB) + 0xD);
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->mC) = (u8) ((((Rec_func_80190FB0_temp_s0 *) temp_s0)->mC) + 0xD);
            (((Rec_func_80190FB0_temp_s0 *) temp_s0)->m26) = (u16) ((((Rec_func_80190FB0_temp_s0 *) temp_s0)->m26) - 0x4B0);
        }
    }
    if ((s16) D_801936BC.m1B8 == 0) {
        if (D_800D52B8 != 0) {
            do {
                func_80031FB0(1);
            } while (D_800D52B8 != 0);
        }
        if ((D_800CFB2C & 0x100) && (D_801936BC.m1E9 == 0)) {
            func_80193424(0xC68);
            D_801936BC.m1E9 = 1U;
        }
        func_801915B8();
    }
    func_8019162C();
    func_80191328();
    temp_v0 = D_801936BC.m1B8 + 1;
    D_801936BC.m1B8 = temp_v0;
    if ((s16) temp_v0 == 0xAA) {
        D_801936BC.m1B4 = 0xA;
        D_801936BC.m1EA = 2;
        D_801936BC.m1E2 = 0x10;
        D_801936BC.m1B8 = 0U;
        D_801936BC.m1B6 = (u16) (D_801936BC.m1B6 + 1);
    }
    M2C_FIELD(D_801936BC.m208, s16 *, 0xEB56) = 1;
    (((Rec_func_80190FB0_temp_s0 *) temp_s0)->m4) = 0x3C;
    (((Rec_func_80190FB0_temp_s0 *) temp_s0)->m5) = 0x3C;
    (((Rec_func_80190FB0_temp_s0 *) temp_s0)->m6) = 0x3C;
}
