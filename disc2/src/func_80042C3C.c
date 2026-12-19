/* identical to func_80042C64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot  */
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

typedef struct { s16 h[5]; } _B10;
typedef struct { u8 b[8]; } _B8;

s32 func_80015FE8();                                /* extern */
M2C_UNK func_8001BF10(s32, s16, M2C_UNK *, s16 *);  /* extern */
s32 func_8002959C(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8002CEB0(M2C_UNK *, s32, M2C_UNK *);   /* extern */
M2C_UNK func_80039498(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80039530(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_80042A84(void *);                      /* extern */
u32 *func_80047098(s32 *, s16, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_8004FB78(s32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8005BA00(M2C_UNK, void *);             /* extern */
M2C_UNK func_8008DB5C(M2C_UNK *, s16 *, s16 *);     /* extern */
M2C_UNK func_8008E1AC(void *, M2C_UNK *);           /* extern */
extern _B10 D_80011010;
extern _B8 D_8001101C;
extern M2C_UNK D_800A6D36;
extern M2C_UNK D_800A6F4C;
extern M2C_UNK D_800A6F98;
extern s32 D_800DCB80;

void func_80042C3C(void *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    s16 sp10[6];
    s32 sp20[8];
    s16 sp40[4];
    s32 sp48[2];
    M2C_UNK var_a3;
    s16 temp_v1_2;
    s32 temp_v1;
    u32 *var_s0_2;
    u8 temp_v1_3;
    void *temp_s2;
    s32 temp_hit;
    
    *(_B10 *)&sp10[0] = D_80011010;
    *(_B8 *)&sp48[0] = D_8001101C;
    if (M2C_FIELD(arg0, u8 *, 7) == 0) {
        M2C_FIELD(arg0, u8 *, 7) = 1U;
        M2C_FIELD(arg0, s32 *, 0x14C) = (s32) ((&sp10[0])[(u16) M2C_FIELD(arg0, u16 *, 0x154) >> 0xD] + 0x70000);
        ((void (*)()) *((M2C_UNK *)((s8 *)&D_800A6F4C + ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) * 4))))(arg0);
        M2C_FIELD(arg0, s8 *, 0x16B) = 0;
        M2C_FIELD(arg0, s8 *, 0x16A) = 0;
        M2C_FIELD(arg0, s16 *, 0x15A) = 0;
        temp_v1 = M2C_FIELD(arg0, s32 *, 0) & 0x1FFFFFFF;
        M2C_FIELD(arg0, s32 *, 0) = temp_v1;
        M2C_FIELD(arg0, s32 *, 0) = (s32) (temp_v1 | ((M2C_FIELD(arg0, u16 *, 0x154) & 0xE000) << 0x10));
    }
    if (!(arg3 & 0x100)) {
        s32 hitIdx = (M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) - 1;
        if (((u32) (*((u8 *)((s8 *)&D_800A6D36 + (hitIdx * 3))) & 0x7F) < (u8) M2C_FIELD(arg0, u8 *, 0x14D))) {
            M2C_FIELD(arg0, s16 *, 6) = 1;
            return;
        }
    }
    if (func_8002959C(arg0, arg1, arg2, 0x200) != 0) {
        M2C_FIELD(arg0, s16 *, 6) = 1;
    }
    if (!(arg3 & 0x100)) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x14D) >= 0x15U) {
            M2C_FIELD(arg0, s16 *, 6) = 1;
            M2C_FIELD(arg0, s32 *, 0x144) = 0;
            M2C_FIELD(arg0, s16 *, 0x148) = 0;
            return;
        }
        goto block_11;
    }
block_11:
    temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 0x198);
    func_8008E1AC(arg0 + 0x74, arg0 + 0x24);
    sp40[0] = 0;
    temp_v1_2 = M2C_FIELD(arg0, u8 *, 0x14D);
    sp40[1] = 0;
    sp40[2] = 0x12C - ((temp_v1_2 - 5) * 0xF);
    func_8008DB5C(arg0 + 0x24, sp40, sp40);
    func_8002CEB0(arg0 + 0x24, temp_s2 + 0x18, sp20);
    func_8002CEB0(sp20, temp_s2 + 0x624, sp20);
    func_8002CEB0(sp20, temp_s2 + 0x6D0, sp20);
    func_8002CEB0(sp20, temp_s2 + 0x77C, sp20);
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x10C);
    if (temp_v1_2 != 0) {
        if (temp_v1_2 < M2C_FIELD(arg0, s16 *, 0x1C2)) {
            temp_v1_3 = M2C_FIELD(arg0, u8 *, 0x14D);
            if ((temp_v1_3 < 6U) && (temp_v1_3 & 1)) {
                func_80042A84(arg0);
            }
        }
        if (M2C_FIELD(arg0, s16 *, 0x10C) < sp20[6]) {
            func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), sp20, NULL);
            if (M2C_FIELD(arg0, s8 *, 0x16A) == 0) {
                M2C_FIELD(arg0, s8 *, 0x16A) = 1;
                func_8005BA00(0x01070001, arg0 + 0x38);
            }
        }
    }
    var_s0_2 = NULL;
    if ((u32) (M2C_FIELD(arg0, u8 *, 0x14D) - 7) < 5U) {
        sp20[6] += 0xC8;
        var_a3 = 0x20001;
        if (M2C_FIELD(arg0, u16 *, 0x154) & 0x2000) {
            var_a3 = 0x60001;
        }
        var_s0_2 = func_80047098(&sp20[5], M2C_FIELD(arg0, s16 *, 0x76), sp48, var_a3);
        if (var_s0_2 != NULL) {
            M2C_FIELD(arg0, u32 **, 0x1D8) = var_s0_2;
        }
        sp20[6] -= 0xC8;
    }
    sp20[5] += sp40[0];
    sp20[7] += sp40[2];
    func_8004FB78(&sp20[5], 0xA, 0x2080, 0);
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x14D) - 7) < 6U) && (D_800DCB80 != 0)) {
        M2C_FIELD(arg0, s16 *, 6) = 6;
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x30010;
        func_8002959C(arg0, arg1, arg2, 0x400);
        func_8005BA00(0x01000001, arg0 + 0x38);
        func_80039498(6, 0);
        func_80039530(3, 0xC8, 0);
        return;
    }
    if ((var_s0_2 != NULL) && (var_s0_2 != (u32 *)0xFF)) {
        func_8005BA00(0x01060001, arg0 + 0x38);
        M2C_FIELD(arg0, s8 *, 0x16B) = 2;
        func_80039530(8, 0xA0, 0);
    }
    if ((M2C_FIELD(arg0, s8 *, 0x16B) != 0) && !(*M2C_FIELD(temp_s2, s32 **, 0x9C) & 0x10000)) {
        temp_hit = (s32) M2C_FIELD(arg0, M2C_UNK **, 0x198);
        sp40[0] = 0xC8;
        sp40[1] = 0xC8;
        sp40[2] = 0;
        func_8001BF10(((((u32) *M2C_FIELD(arg0, u32 **, 0x1D8) >> 0x13) & 0x18) << 0x10) | 0xF38, M2C_FIELD(arg0, s16 *, 0x76), (u8 *)temp_hit + 0x7AC, sp40);
        M2C_FIELD(arg0, s8 *, 0x16B) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x16B) - 1);
    }
    if ((M2C_FIELD(arg0, u8 *, 8) == 0xD) && !(M2C_FIELD(arg0, u8 *, 0x14D) & 7)) {
        temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 0x198);
        sp40[0] = 0x100 - (func_80015FE8() * 2);
        sp40[1] = -0x2E8 - (func_80015FE8() * 2);
        sp40[2] = 0x100 - (func_80015FE8() * 2);
        { s32 t2 = (func_80015FE8() * 2) - 0x900; func_8001BF10(0x01262000, (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x76) - t2), temp_s2 + 0x48, sp40); }
    }
    ((void (*)()) *((M2C_UNK *)((s8 *)&D_800A6F98 + ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) * 4))))(arg0);
}
