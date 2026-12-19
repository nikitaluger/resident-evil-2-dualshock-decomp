/* identical to func_8005A444 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_8007CB10();
void func_8007EFD0();
s32 func_80031FB0();
s32 func_8005A954();
s32 func_8005AE28();
s32 func_8007A0D8();
extern char D_800A806C[];
extern s32 D_800CFB2C[];
extern s16 D_800D47D4;
extern s16 D_800D47D6;
extern u8 D_800D7578[];
extern s8 D_800D7579;
extern s8 D_800D757A;
extern u16 D_800D757C;
extern u8 D_800D7580;
extern s8 D_800D7581;
extern s8 D_800D7582;
extern u8 D_800D7588;
extern s8 D_800D7589;
extern s8 D_800D758A;
extern u8 D_800D780E;
extern u8 D_800D780F;
extern u8 D_800DBB28;
extern void *D_800DFD1C;
extern u8 D_800EADF4;

void func_8005A41C(void) {
    s8 __repair_narrow_0;
    int named_sum;
    s16 temp_a1;
    s32 var_s2;
    u32 temp_v0_3;
    u32 var_v0;
    u8 temp_s0;
    u16 temp_s1;
    s32 temp_fin0;
    s32 temp_fin1;
    void *temp_v0;
    void *temp_v0_2;

    if (!(D_800CFB2C[0] & 0x2000)) {
        temp_v0 = (*(D_800A806C + D_800D47D4) * 2) + (named_sum = (s32)D_800CFB2C + 0x4B5C);
        D_800DFD1C = temp_v0;
        temp_v0_2 = temp_v0 + (D_800D47D6 * 2);
        D_800DFD1C = temp_v0_2;
        temp_s0 = M2C_FIELD(temp_v0_2, u8 *, 0);
        temp_s1 = M2C_FIELD(temp_v0_2, u8 *, 1);
        if (D_800DBB28 != 0) {
            do {
                func_80031FB0(1);
            } while (D_800DBB28 != 0);
        }
        if ((temp_s0 & 0x3F) != (D_800D780E & 0x3F)) {
            var_s2 = 1;
            if ((func_8005A954() << 0x18) != 0) {
                (*(u8 *)&D_800D7579) = 0xFF;
            } else {
                (*(u8 *)&D_800D7579) = (s8) (temp_s0 >> 6);
            }
        } else {
            var_s2 = 0;
            if ((temp_s0 >> 6) != 0) {
                if ((D_800D7578[0] != 0) && (D_800D7578[0] != 0xFF)) {
                    func_8007A0D8(D_800D757A, 0x7F, 0x5A);
                    D_800D7578[0] = 0xF;
                }
            } else if (D_800D7578[0] == 2) {
                if (D_800D757A >= 0) {
                    func_8007CB10((s16) D_800D757A, 0, 1);
                    temp_a1 = (D_800D757C * D_800EADF4) / 100;
                    func_8007EFD0((s16) D_800D757A, temp_a1, temp_a1);
                }
                (*(u8 *)&D_800D7579) = 0;
            }
        }
        if (((temp_s1 & 0x3F) != (D_800D780F & 0x3F)) || (var_s2 == 1)) {
            if ((func_8005AE28() << 0x18) != 0) {
                (*(u8 *)&D_800D7581) = 0xFF;
                (*(u8 *)&D_800D7589) = 0xFF;
            } else {
                temp_v0_3 = temp_s1 & 0xFFFF;
                (*(u8 *)&D_800D7581) = (temp_v0_3 >> 6) & 1;
                __repair_narrow_0 = (s8) (temp_v0_3 >> 7);
                (*(u8 *)&D_800D7589) = __repair_narrow_0;
            }
        } else {
            if ((temp_s1 >> 6) & 1) {
                if (D_800D7580 != 0) {
                    func_8007A0D8(D_800D7582, 0x7F, 0x5A);
                }
            }
            var_v0 = temp_s1 >> 7;
            if ((var_v0 != 0) && (D_800D7588 != 0)) {
                func_8007A0D8(D_800D758A, 0x7F, 0x5A);
            }
        }
        { typedef struct { s8 a; s8 b; } P2; *(P2 *)&D_800D780E = *(P2 *)D_800DFD1C; }
    }
}
