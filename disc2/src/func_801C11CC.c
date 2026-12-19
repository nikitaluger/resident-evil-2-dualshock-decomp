/* identical to func_801C11CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80027BEC();
s32 func_80027DBC();
s32 func_8002CEB0();
s32 func_8008DCEC();
s32 func_8008DD1C();
s32 func_8008DD4C();
s32 func_8008DD7C();
extern char D_8009DB00[];
extern char D_8009DB20[];
extern char D_8009DB40[];
extern u8 D_800CE598;
extern char D_800DCB60[];

void func_801C11CC(void *arg0) {
    u8 sp10[0x20];
    u8 sp30[0x20];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s3;
    u32 temp_s2;
    void *temp_t0;

    func_8008DD4C(D_8009DB40);
    func_8002CEB0(D_800DCB60, D_8009DB00, sp10);
    func_8002CEB0(D_8009DB20, D_8009DB00, sp30);
    func_8008DCEC(sp10);
    func_8008DD7C(sp10);
    func_8008DD1C(sp30);
    temp_t0 = M2C_FIELD(arg0, s32 **, 0x198);
    temp_s3 = M2C_FIELD(temp_t0, s32 *, 0x70);
    temp_s1 = M2C_FIELD(temp_t0, s32 *, 0x10);
    temp_s2 = (u32) (M2C_FIELD(temp_t0, s32 *, 4) & 2) >> 1;
    temp_s0 = M2C_FIELD(temp_t0, s32 *, 0x14) + (D_800CE598 * 0x34);
    func_80027BEC(M2C_FIELD(temp_t0, s32 *, 8), M2C_FIELD(temp_t0, s32 *, 0xC) + (D_800CE598 * 0x28), temp_s3, temp_s2);
    func_80027DBC(temp_s1, temp_s0, temp_s3, temp_s2);
}
