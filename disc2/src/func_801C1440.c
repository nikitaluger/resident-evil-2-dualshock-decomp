/* identical to func_801C143C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_800769E0(s32 *, s32); /* matched callee */
M2C_UNK func_80012FB8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_8002BDA8(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8002C1A0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8002C2B0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_8002C350(M2C_UNK);                         /* extern */
M2C_UNK func_80031FB0(M2C_UNK);                     /* extern */
M2C_UNK func_8008FBD4(s32 *, s16 *, s16, M2C_UNK);  /* extern */
s32 func_801BFD9C(M2C_UNK, M2C_UNK);                /* extern */
s16 func_801BFE5C(M2C_UNK);                         /* extern */
extern s32 D_800CFB2C;
extern s8 D_800DFBD2;
extern s32 *D_801C4320;

void func_801C1440(s32 arg0) {
    s16 sp10[4];
    s16 temp_v0;
    s32 *temp_s3;

    temp_s3 = D_801C4320;
    func_8002C1A0(0x101, 0, 7, 3);
    func_8002C2B0(1, 0, 0, 0);
    func_8002C1A0(0x102, 0, 7, 3);
    func_8002C2B0(2, 0, 0, 0);
    func_8002C1A0(0x103, 0, 7, 1);
    func_8002C2B0(3, 0, 0, 0);
    func_800769E0(temp_s3, 0x47B);
    D_800DFBD2 = 2;
    func_80012FB8(0xE8, 0x80198000, 0, "MEMORY CARD BG");
    func_8002BDA8(0, 0);
    func_8002C1A0(0x200, -0x1800, 7, 1);
loop_1:
    if (func_8002C350(0) == 0) {
        func_80031FB0(1);
        goto loop_1;
    }
    sp10[0] = (s16) ((s32) (0x68 - func_801BFE5C(0x22)) / 2);
    sp10[2] = 0x140 - (((s32) (0x68 - func_801BFE5C(0x22)) / 2) * 2);
    sp10[1] = 0x114;
    sp10[3] = 0xE;
    func_8008FBD4((s8 *) (s8 *) temp_s3 + 0x9F4, sp10, sp10[0], 0x24);
    sp10[1] = 0x18C;
    sp10[3] = 0x14;
    func_8008FBD4((s8 *) temp_s3 + 0xA24, sp10, sp10[0], 0x9C);
    sp10[1] = 0x24;
    sp10[3] = 0xE;
    func_8008FBD4((s8 *) temp_s3 + 0xA0C, sp10, sp10[0], 0x114);
    sp10[1] = 0x9C;
    sp10[3] = 0x14;
    func_8008FBD4((s8 *) temp_s3 + 0xA3C, sp10, sp10[0], 0x18C);
    M2C_FIELD(temp_s3, s16 *, 0x18) = 0;
    M2C_FIELD(temp_s3, s16 *, 0x24) = (s16) (((s32) (0x68 - func_801BFE5C(0x22)) / 2) - 4);
    M2C_FIELD(temp_s3, s16 *, 0x26) = 0x32;
    M2C_FIELD(temp_s3, s16 *, 0x28) = (s16) (func_801BFE5C(0x22) + 0xE2);
    M2C_FIELD(temp_s3, s16 *, 0x2A) = 0x6A;
    M2C_FIELD(temp_s3, s16 *, 0x11DA) = 0;
    temp_v0 = func_801BFD9C(0x46, 1) - 0xB;
    M2C_FIELD(temp_s3, s16 *, 0x11E4) = temp_v0;
    M2C_FIELD(temp_s3, s16 *, 0x11DC) = temp_v0;
    M2C_FIELD(temp_s3, s16 *, 0x11DE) = 0x3C;
    M2C_FIELD(temp_s3, s16 *, 0x11E6) = 0x88;
    M2C_FIELD(temp_s3, s16 *, 0x11E8) = 0xE6;
    M2C_FIELD(temp_s3, s16 *, 0x11E0) = 0xE6;
    M2C_FIELD(temp_s3, s16 *, 0x11EA) = 0x2A;
    M2C_FIELD(temp_s3, s16 *, 0x11E2) = 0x2A;
    M2C_FIELD(temp_s3, s8 *, 0x11D7) = 1;
    M2C_FIELD(temp_s3, s8 *, 0x11D8) = 1;
    M2C_FIELD(temp_s3, s8 *, 0x15) = 0;
    M2C_FIELD(temp_s3, s16 *, 0x1A) = 0;
    M2C_FIELD(temp_s3, s8 *, 0x16) = 0;
    M2C_FIELD(temp_s3, s8 *, 0x17) = 0;
    M2C_FIELD(temp_s3, s8 *, 0x11D5) = 0;
    M2C_FIELD(temp_s3, s8 *, 0x11D6) = 0;
    if (!(arg0 & 0xFF) || (D_800CFB2C & 0x01000000)) {
        M2C_FIELD(temp_s3, s8 *, 0x11D8) = 0;
    }
    M2C_FIELD(temp_s3, s8 *, 0x11D4) = 0;
    if (D_800CFB2C & 0x01080000) {
        M2C_FIELD(temp_s3, s8 *, 0x11D4) = 1;
    }
    func_80031FB0(2);
}
