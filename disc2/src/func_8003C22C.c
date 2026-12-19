/* identical to func_8003C210 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

u32 func_8002959C(u8 *, u32, u32, u32); /* matched callee */
s32 func_80077318(s32, u32); /* matched callee */
M2C_UNK func_8001653C(u8 *, M2C_UNK, s32, M2C_UNK, void *); /* extern */
M2C_UNK func_80046084(u8 *);                        /* extern */
extern u8 D_800CE5D2;
extern M2C_UNK D_800D47EC;
extern M2C_UNK D_800D480C;

typedef struct {
    char pad0[0x4];
    s32 m4;
    u8 m8;
    char pad9[0x87];
    s16 m90;
    s16 m92;
    char pad94[0x4];
    s16 m98;
    s16 m9A;
    s16 m9C;
    s16 m9E;
    char padA0[0x6E];
    u16 m10E;
    char pad110[0x3C];
    s32 m14C;
    char pad150[0x30];
    u32 m180;
    u32 m184;
    char pad188[0x10];
    void *m198;
    char pad19C[0x18];
    void *m1B4;
    void *m1B8;
    char pad1BC[0x4];
    s8 m1C0;
    s8 m1C1;
    char pad1C2[0x6];
    s16 m1C8;
    char pad1CA[0x2];
    s16 m1CC;
    char pad1CE[0x2];
    s16 m1D0;
    char pad1D2[0x1];
    s8 m1D3;
} Rec_func_8003C210_arg0;
typedef struct {
    char pad0[0x5F8];
    s16 m5F8;
    s16 m5FA;
    s16 m5FC;
    s16 m5FE;
    s16 m600;
    s16 m602;
} Rec_func_8003C210_temp_v1;
typedef struct {
    char pad0[0xA14];
    s32 mA14;
    char padA18[0x28];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x30];
    s16 mA7C;
    s16 mA7E;
    s16 mA80;
    char padA82[0x6];
    void *mA88;
    char padA8C[0x1C];
    void *mAA8;
    s16 mAAC;
    s16 mAAE;
} Rec_func_8003C210_temp_s0;
typedef struct {
    char pad0[0xA14];
    s32 mA14;
    char padA18[0x28];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x30];
    s16 mA7C;
    s16 mA7E;
    s16 mA80;
    char padA82[0x6];
    void *mA88;
    char padA8C[0x1C];
    void *mAA8;
    s16 mAAC;
    s16 mAAE;
} Rec_func_8003C210_temp_s0_2;
typedef struct {
    char pad0[0xA14];
    s32 mA14;
    char padA18[0x28];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x32];
    s16 mA7E;
    char padA80[0x2C];
    s16 mAAC;
    s16 mAAE;
    char padAB0[0x10];
    s32 mAC0;
    char padAC4[0x28];
    s32 mAEC;
    s32 mAF0;
    s32 mAF4;
    char padAF8[0x32];
    s16 mB2A;
    char padB2C[0x2C];
    s16 mB58;
    s16 mB5A;
    char padB5C[0x10];
    s32 mB6C;
    char padB70[0x28];
    s32 mB98;
    s32 mB9C;
    s32 mBA0;
    char padBA4[0x32];
    s16 mBD6;
    char padBD8[0x2C];
    s16 mC04;
    s16 mC06;
    char padC08[0x10];
    s32 mC18;
    char padC1C[0x28];
    s32 mC44;
    s32 mC48;
    s32 mC4C;
    char padC50[0x32];
    s16 mC82;
    char padC84[0x2C];
    s16 mCB0;
    s16 mCB2;
} Rec_func_8003C210_temp_v0;

void func_8003C22C(u8 *arg0) {
    s32 var_a2;
    s32 var_a3;
    u8 temp_v1_2;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_v0;
    void *temp_v1;

    (((Rec_func_8003C210_arg0 *) arg0)->m4) = 1;
    (((Rec_func_8003C210_arg0 *) arg0)->m1D0) = 0;
    (((Rec_func_8003C210_arg0 *) arg0)->m1CC) = 0;
    (((Rec_func_8003C210_arg0 *) arg0)->m1C8) = 0;
    (((Rec_func_8003C210_arg0 *) arg0)->m1D3) = 0;
    (((Rec_func_8003C210_arg0 *) arg0)->m1B4) = arg0;
    (((Rec_func_8003C210_arg0 *) arg0)->m1B8) = arg0;
    (((Rec_func_8003C210_arg0 *) arg0)->m14C) = 2;
    func_8002959C(arg0, (((Rec_func_8003C210_arg0 *) arg0)->m180), (((Rec_func_8003C210_arg0 *) arg0)->m184), 0x100U);
    var_a3 = 0x1F4;
    temp_v1 = (((Rec_func_8003C210_arg0 *) arg0)->m198); { }
    (((Rec_func_8003C210_arg0 *) arg0)->m1C1) = 8;
    (((Rec_func_8003C210_arg0 *) arg0)->m1C0) = 0;
    (((Rec_func_8003C210_temp_v1 *) temp_v1)->m5FC) = 0x60;
    (((Rec_func_8003C210_temp_v1 *) temp_v1)->m5FE) = 0x60;
    (((Rec_func_8003C210_temp_v1 *) temp_v1)->m600) = 0x200;
    (((Rec_func_8003C210_temp_v1 *) temp_v1)->m5F8) = 0;
    (((Rec_func_8003C210_temp_v1 *) temp_v1)->m5FA) = 0;
    (((Rec_func_8003C210_temp_v1 *) temp_v1)->m602) = 0x138;
    temp_v1_2 = (((Rec_func_8003C210_arg0 *) arg0)->m8);
    var_a2 = 0x258;
    if ((temp_v1_2 == 1) || (temp_v1_2 == 3) || (temp_v1_2 == 5) || (temp_v1_2 == 7) || (temp_v1_2 == 9)) {
        var_a3 = 0x1A4;
        var_a2 = 0x208;
        (((Rec_func_8003C210_arg0 *) arg0)->m98) = -0x546;
        (((Rec_func_8003C210_arg0 *) arg0)->m9A) = 0x15E;
        (((Rec_func_8003C210_arg0 *) arg0)->m9E) = 0x546;
        (((Rec_func_8003C210_arg0 *) arg0)->m9C) = 0x15E;
        (((Rec_func_8003C210_arg0 *) arg0)->m90) = 0x15E;
        (((Rec_func_8003C210_arg0 *) arg0)->m92) = 0x15E;
    }
    if ((((Rec_func_8003C210_arg0 *) arg0)->m8) == 0xE) {
        temp_s0 = (((Rec_func_8003C210_arg0 *) arg0)->m198);
        (((Rec_func_8003C210_arg0 *) arg0)->m98) = -0x546;
        (((Rec_func_8003C210_arg0 *) arg0)->m9A) = 0x15E;
        (((Rec_func_8003C210_arg0 *) arg0)->m9E) = 0x546;
        (((Rec_func_8003C210_arg0 *) arg0)->m9C) = 0x15E;
        (((Rec_func_8003C210_arg0 *) arg0)->m90) = 0x15E;
        (((Rec_func_8003C210_arg0 *) arg0)->m92) = 0x15E;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA14) = 0;
        if (func_80077318((s32) &D_800D47EC, 0x50U) != 0) {
            (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA14) = 1;
        }
        var_a3 = 0x1A4;
        var_a2 = 0x208;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA88) = (void *) (temp_s0 + 0x48);
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA40) = 0x42;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mAA8) = temp_s0;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA44) = -0x28E;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA48) = 0;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA7C) = 0;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA7E) = 0;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mA80) = 0;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mAAC) = 0;
        (((Rec_func_8003C210_temp_s0 *) temp_s0)->mAAE) = 0;
    }
    if ((((Rec_func_8003C210_arg0 *) arg0)->m8) == 0xF) {
        temp_s0_2 = (((Rec_func_8003C210_arg0 *) arg0)->m198);
        (((Rec_func_8003C210_arg0 *) arg0)->m98) = -0x32A;
        (((Rec_func_8003C210_arg0 *) arg0)->m9A) = 0xFA;
        (((Rec_func_8003C210_arg0 *) arg0)->m9E) = 0x32A;
        (((Rec_func_8003C210_arg0 *) arg0)->m9C) = 0xFA;
        (((Rec_func_8003C210_arg0 *) arg0)->m90) = 0xFA;
        (((Rec_func_8003C210_arg0 *) arg0)->m92) = 0xFA;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA14) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA88) = (void *) (temp_s0_2 + 0x48);
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA40) = 8;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mAA8) = temp_s0_2;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA44) = -0x1AD;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA48) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA7C) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA7E) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA80) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mAAC) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mAAE) = 0;
        (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA14) = (s32) ((((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA14) | 0x40);
        if (func_80077318((s32) &D_800D480C, 0xFFU) != 0) {
            (((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA14) = (s32) ((((Rec_func_8003C210_temp_s0_2 *) temp_s0_2)->mA14) | 1);
        }
        var_a3 = 0x172;
        var_a2 = 0x1CC;
    }
    if (((((Rec_func_8003C210_arg0 *) arg0)->m8) == 1) || ((((Rec_func_8003C210_arg0 *) arg0)->m8) == 3) || ((((Rec_func_8003C210_arg0 *) arg0)->m8) == 5) || ((((Rec_func_8003C210_arg0 *) arg0)->m8) == 7) || ((((Rec_func_8003C210_arg0 *) arg0)->m8) == 9)) {
        temp_v0 = (((Rec_func_8003C210_arg0 *) arg0)->m198);
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mA40) = -0x28;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mA44) = -0x170;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mAEC) = -0x30;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mAF0) = -0x20;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mB98) = -0x5B;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mB9C) = 0x61;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mC44) = -1;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mC48) = 0x7F;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mA48) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mAAC) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mAAE) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mA7E) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mAF4) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mB58) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mB5A) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mB2A) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mBA0) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mC04) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mC06) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mBD6) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mC4C) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mCB0) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mCB2) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mC82) = 0;
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mA14) = (s32) ((((Rec_func_8003C210_temp_v0 *) temp_v0)->mA14) | 0x41);
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mAC0) = (s32) ((((Rec_func_8003C210_temp_v0 *) temp_v0)->mAC0) | 0x41);
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mB6C) = (s32) ((((Rec_func_8003C210_temp_v0 *) temp_v0)->mB6C) | 0x41);
        (((Rec_func_8003C210_temp_v0 *) temp_v0)->mC18) = (s32) ((((Rec_func_8003C210_temp_v0 *) temp_v0)->mC18) | 0x41);
    }
    if (!(D_800CE5D2 & 1)) {
        func_8001653C(arg0 + 0x16C, 0, var_a3 | (var_a2 << 0x10), 0, (((Rec_func_8003C210_arg0 *) arg0)->m198) + 0x5C);
    }
    if (((((Rec_func_8003C210_arg0 *) arg0)->m10E) & 0xFFF) == 0xC) {
        func_80046084(arg0);
    }
}
