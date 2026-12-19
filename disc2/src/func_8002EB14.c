/* identical to func_8002EAF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_8002EC8C(void *); /* matched callee */
M2C_UNK func_80027160(void *, s32, s32, void *);    /* extern */
M2C_UNK func_8002E7A4(void *);                      /* extern */
s32 func_8002EA5C(s32, u8, s32);                    /* extern */
extern void *D_800CE2DC;
extern u8 D_800CFB35;
extern s16 D_800D47D8;

typedef struct { s32 w[8]; } Blk32;
extern Blk32 D_800DCB60;
extern Blk32 D_800E2A48;

void func_8002EB14(void *arg0) {
    volatile s32 m[8];
    Blk32 saved;
    s32 temp_s1;
    volatile s32 M_cut[8];

    if ((D_800CFB35 == 2) || (func_8002EA5C(M2C_FIELD(D_800CE2DC, s32 *, 0x24) + (D_800D47D8 << 5), D_800CFB35, arg0 + 0x38) & 0xFF)) {
        func_8002E7A4(arg0);
        temp_s1 = M2C_FIELD(arg0, s32 *, 0x198);
        M2C_FIELD(arg0, s32 *, 0x198) = (s32) M2C_FIELD(arg0, s32 *, 0x1A4);
        saved = D_800DCB60;
        D_800DCB60 = D_800E2A48;
        func_8002EC8C(arg0);
        func_80027160(arg0, M2C_FIELD(arg0, s32 *, 0x198), M2C_FIELD(arg0, s32 *, 0), arg0 + 0x38);
        D_800DCB60 = saved;
        M2C_FIELD(arg0, s32 *, 0x198) = temp_s1;
    }
}
