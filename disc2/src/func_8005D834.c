/* identical to func_8005D85C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80017054(void *, u8, s32, s32);
void func_8004BAC8(void *, void *, ...);
void func_8005FB8C(void *);
void func_8008E1AC(void *,  void *);

typedef struct {
    char pad0[0x104];
    u8 m104;
    u8 m105;
    char pad106[0x8];
    u16 m10E;
    char pad110[0x88];
    void *m198;
} Rec_func_8005D85C_arg0;
typedef struct {
    char pad0[0x764];
    s32 m764;
    char pad768[0x4];
    s32 m76C;
    s32 m770;
    s32 m774;
    s32 m778;
    char pad77C[0x298];
    s32 mA14;
    char padA18[0x4];
    s32 mA1C;
    s32 mA20;
    s32 mA24;
    s32 mA28;
} Rec_func_8005D85C_temp_v0;
typedef struct {
    char pad0[0x2C];
    s32 m2C;
    s32 m30;
    s32 m34;
    char pad38[0x3C];
    s32 m74;
    char pad78[0x1C];
    s32 m94;
    char pad98[0xA28];
    s32 mAC0;
    char padAC4[0x28];
    s32 mAEC;
    s32 mAF0;
    s32 mAF4;
    char padAF8[0x30];
    s16 mB28;
    s16 mB2A;
    s16 mB2C;
    char padB2E[0x6];
    s32 mB34;
    char padB38[0x1C];
    s32 mB54;
} Rec_func_8005D85C_temp_v0_2;
typedef struct {
    char pad0[0x88];
    void *m88;
} Rec_func_8005D85C_temp_v1;
typedef struct {
    char pad0[0xB48];
    void *mB48;
} Rec_func_8005D85C_temp_a1;
typedef struct {
    char pad0[0x88];
    void *m88;
} Rec_func_8005D85C_temp_v1_2;
typedef struct {
    char pad0[0xAC0];
    s32 mAC0;
    char padAC4[0x84];
    void *mB48;
} Rec_func_8005D85C_temp_v1_3;
typedef struct {
    char pad0[0x10];
    s16 m10;
} Rec_func_8005D85C_temp_a2_2;

void func_8005D834(void *arg0) {
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v74;
    s32 temp_t0;
    s32 temp_t1;
    void *temp_a1;
    void *temp_a2_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;
    void *temp_v1_2;

    M2C_FIELD((((Rec_func_8005D85C_arg0 *) arg0)->m198), s32 *, 0xA14) = 0;
    if ((((Rec_func_8005D85C_arg0 *) arg0)->m10E) & 0x800) {
        temp_v0 = (((Rec_func_8005D85C_arg0 *) arg0)->m198);
        (((Rec_func_8005D85C_temp_v0 *) temp_v0)->mA14) = 0;
        (((Rec_func_8005D85C_temp_v0 *) temp_v0)->m76C) = (s32) (((Rec_func_8005D85C_temp_v0 *) temp_v0)->mA1C);
        (((Rec_func_8005D85C_temp_v0 *) temp_v0)->m774) = (s32) (((Rec_func_8005D85C_temp_v0 *) temp_v0)->mA24);
        (((Rec_func_8005D85C_temp_v0 *) temp_v0)->m764) = 1;
        (((Rec_func_8005D85C_temp_v0 *) temp_v0)->m770) = (s32) (((Rec_func_8005D85C_temp_v0 *) temp_v0)->mA20);
        (((Rec_func_8005D85C_temp_v0 *) temp_v0)->m778) = (s32) (((Rec_func_8005D85C_temp_v0 *) temp_v0)->mA28);
    }
    temp_v0_2 = (((Rec_func_8005D85C_arg0 *) arg0)->m198);
    temp_v74 = (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->m74);
    temp_a2 = (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->m94);
    temp_a3 = (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->m2C);
    temp_t0 = (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->m30);
    temp_t1 = (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->m34);
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mAC0) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mB28) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mB2A) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mB2C) = 0;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mB34) = temp_v74;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mB54) = temp_a2;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mAEC) = temp_a3;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mAF0) = temp_t0;
    (((Rec_func_8005D85C_temp_v0_2 *) temp_v0_2)->mAF4) = temp_t1;
    func_8008E1AC((u8*)temp_v0_2 + 0xB28,  (u8*)temp_v0_2 + 0xAD8);
    temp_v1_2 = (((Rec_func_8005D85C_arg0 *) arg0)->m198);
    func_80017054((u8*)temp_v1_2 + 4, (((Rec_func_8005D85C_arg0 *) arg0)->m104), 0, (((Rec_func_8005D85C_arg0 *) arg0)->m105) + 0x1E0);
    func_80017054((u8*)(((Rec_func_8005D85C_arg0 *) arg0)->m198) + 0x610, (((Rec_func_8005D85C_arg0 *) arg0)->m104), 0, (((Rec_func_8005D85C_arg0 *) arg0)->m105) + 0x1E0);
    func_80017054((u8*)(((Rec_func_8005D85C_arg0 *) arg0)->m198) + 0x6BC, (((Rec_func_8005D85C_arg0 *) arg0)->m104), 0, (((Rec_func_8005D85C_arg0 *) arg0)->m105) + 0x1E0);
    func_80017054((u8*)(((Rec_func_8005D85C_arg0 *) arg0)->m198) + 0x814, (((Rec_func_8005D85C_arg0 *) arg0)->m104), 0, (((Rec_func_8005D85C_arg0 *) arg0)->m105) + 0x1E0);
    func_80017054((u8*)(((Rec_func_8005D85C_arg0 *) arg0)->m198) + 0x8C0, (((Rec_func_8005D85C_arg0 *) arg0)->m104), 0, (((Rec_func_8005D85C_arg0 *) arg0)->m105) + 0x1E0);
    temp_v1_2 = (((Rec_func_8005D85C_arg0 *) arg0)->m198);
    M2C_FIELD((((Rec_func_8005D85C_temp_v1_2 *) temp_v1_2)->m88), s16 *, 0x10) = 0;
    func_8004BAC8(arg0, temp_v1_2);
    temp_a1 = (((Rec_func_8005D85C_arg0 *) arg0)->m198);
    M2C_FIELD((((Rec_func_8005D85C_temp_a1 *) temp_a1)->mB48), s16 *, 0x10) = 0;
    func_8004BAC8(arg0, (u8*)temp_a1 + 0xAC0);
    if ((((Rec_func_8005D85C_arg0 *) arg0)->m10E) & 0x200) {
        temp_v1_2 = (((Rec_func_8005D85C_arg0 *) arg0)->m198);
        M2C_FIELD((((Rec_func_8005D85C_temp_v1_2 *) temp_v1_2)->m88), s16 *, 0x10) = 0x1000;
        func_8004BAC8(arg0, temp_v1_2);
        temp_v1_2 = (((Rec_func_8005D85C_arg0 *) arg0)->m198);
        temp_a2_2 = (((Rec_func_8005D85C_temp_v1_3 *) temp_v1_2)->mB48);
        (((Rec_func_8005D85C_temp_v1_3 *) temp_v1_2)->mAC0) = (s32) ((((Rec_func_8005D85C_temp_v1_3 *) temp_v1_2)->mAC0) | 1);
        (((Rec_func_8005D85C_temp_a2_2 *) temp_a2_2)->m10) = 0x1000;
        func_8004BAC8(arg0, (u8*)temp_v1_2 + 0xAC0, temp_a2_2);
        func_8005FB8C(arg0);
    }
}
