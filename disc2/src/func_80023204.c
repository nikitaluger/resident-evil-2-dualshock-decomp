/* identical to func_80023204 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */

s32 func_80015FE8();
s32 func_8001CBE8();
s32 func_80047098();
s32 func_8004FB78();
s32 func_8005278C();
extern u8 D_80010964[];
extern char D_8009DB00[];
extern s32 D_800CFB40;
extern s32 D_800CFB44;
extern s32 D_800CFB48;
extern s32 D_800DCB80;
extern void *D_800DCB88;
typedef struct {
    u8 fill0[8];
    s8 Add_x;
    s8 Add_y;
    u8 fill1[2];
    s16 Speed_x;
    s16 Speed_y;
    u8 fill2[0x10];
    u8 Anm_time;
    u8 Anm_cnt;
    u8 fill3[0x4E];
    s32 *pAnmseq;
} EW46;

void func_80023204(void) {
    s32 saved_reg_s0;
    s32 sp10[3];
    s32 sp20[2];
    s16 temp_a0;
    s32 temp_v0;
    

    { typedef struct { s32 a; s32 b; } __attribute__((packed)) P8; *(P8 *)&sp20[0] = *(P8 *)&D_80010964; }
    M2C_FIELD(D_800DCB88, u8 *, 2) -= 1;
    if (M2C_FIELD(D_800DCB88, u8 *, 2) == 0) {
        M2C_FIELD(D_800DCB88, s8 *, 9) = -0xA;
    }
    if (M2C_FIELD(D_800DCB88, u8 *, 3) != 0) {
        if (M2C_FIELD(D_800DCB88, u8 *, 2) == 3) {
            func_8001CBE8(0x040C2000, 0, D_8009DB00, D_800DCB88 + 0x34);
            if (saved_reg_s0 == 2) {
                func_8001CBE8((((func_80015FE8() % 5) * 0x64) + 0x2100) | 0x05060000, 0, D_8009DB00, D_800DCB88 + 0x34);
            }
        }
    } else {
        sp10[0] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x34);
        sp10[1] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x36);
        sp10[2] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x38);
        temp_a0 = M2C_FIELD(D_800DCB88, s16 *, 0x34);
        saved_reg_s0 = 0;
        temp_v0 = func_8005278C(temp_a0, temp_a0);
        if (temp_v0 != 0) {
            if (temp_v0 < M2C_FIELD(D_800DCB88, s16 *, 0x36)) {
                M2C_FIELD(D_800DCB88, u16 *, 0x3A) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 0x3A) * 0x41) / 100);
                func_8001CBE8(0x030F2000, 0, D_8009DB00, D_800DCB88 + 0x34);
                saved_reg_s0 = 3;
            }
        }
        if (func_80047098(sp10, M2C_FIELD(D_800DCB88, s16 *, 0x22), sp20, 0x20010) != 0) {
            D_800CFB40 = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x34);
            D_800CFB44 = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x36);
            saved_reg_s0 = 2;
            D_800CFB48 = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x38);
        }
        if (func_8004FB78(sp10, 2, 0x2000, 0) < sp10[1]) {
            saved_reg_s0 = 1;
        }
        if (D_800DCB80 != 0) {
            saved_reg_s0 = 1;
            M2C_FIELD(D_800DCB88, u16 *, 0x3A) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 0x3A) * 0x46) / 100);
        }
        if (saved_reg_s0 != 0) {
            EW46 *pEsp;
            EW46 *pE2;
            pEsp = (EW46 *)D_800DCB88;
            pEsp->Add_x = 0;
            pEsp->Speed_x = 0;
            pE2 = (EW46 *)D_800DCB88;
            pE2->Add_y = 0;
            M2C_FIELD(D_800DCB88, u8 *, 0x21) = 0xCU;
            M2C_FIELD(D_800DCB88, u8 *, 0x20) = (u8) M2C_FIELD((M2C_FIELD(D_800DCB88, s32 *, 0x70) + (M2C_FIELD(D_800DCB88, u8 *, 0x21) << 3)), u8 *, 2);
            M2C_FIELD(D_800DCB88, s16 *, 0xE) = 0x14;
            M2C_FIELD(D_800DCB88, u8 *, 2) = 6U;
            M2C_FIELD(D_800DCB88, u8 *, 3) = 1U;
        }
    }
}
