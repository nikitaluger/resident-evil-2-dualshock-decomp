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
s32 func_8002C83C();
s32 func_8002CEB0();
s32 func_8002D104();
s32 func_8002D260();
s32 func_8002D3E4();
s32 func_8002D734();
s32 func_8002EF6C();
s32 func_80076F40();
s32 func_8008D67C();
s32 func_8008DCEC();
s32 func_8008DD1C();
s32 func_8008DD4C();
s32 func_8008DD7C();
s32 func_8008E1AC();
extern char D_8009DB20[];
extern char D_8009DB40[];
extern void *D_800CE2DC;
extern char D_800D02DC[];
extern char D_800DCB60[];

void func_8003640C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp10;
    s32 *temp_s0;
    s32 *temp_s0_2;
    s32 *var_s1;
    s32 temp_s2;
    s32 temp_v1;
    s32 var_a2;
    s32 var_a3;
    s32 var_v0;
    u16 temp_v0;
    u32 var_s5;
    u8 temp_s7;
    void *temp_s0_3;
    void *temp_s3;

    var_a2 = arg2;
    var_a3 = arg3;
    temp_s7 = M2C_FIELD(D_800CE2DC, u8 *, 2);
    var_s5 = 0;
    if (temp_s7 != 0) {
        var_s1 = D_800D02DC;
        do {
            temp_v1 = M2C_FIELD(var_s1, s32 *, 0);
            var_s5 += 1;
            if (temp_v1 & 1) {
                var_v0 = var_s5 < temp_s7;
                if (!(temp_v1 & 0x80000)) {
                    temp_s0 = var_s1 + 0x24;
                    func_8008E1AC(var_s1 + 0x74, temp_s0, var_a2, var_a3);
                    temp_s0_2 = var_s1 + 0x54;
                    func_8002CEB0(M2C_FIELD(var_s1, s32 **, 0x80), temp_s0, temp_s0_2);
                    temp_s3 = var_s1 + 0x68;
                    if (M2C_FIELD(var_s1, u8 *, 8) == 2) {
                        M2C_FIELD(var_s1, s32 *, 0x6C) -= 0x384;
                    }
                    func_80076F40(temp_s3);
                    func_8008DD4C(D_8009DB40);
                    func_8008D67C(D_8009DB20, temp_s0_2, &sp10);
                    func_8008DD1C(&sp10);
                    func_8002CEB0(D_800DCB60, temp_s0_2, &sp10);
                    func_8008DCEC(&sp10);
                    func_8008DD7C(&sp10);
                    temp_s2 = ((u32) M2C_FIELD(var_s1, u32 *, 0x10) >> 1) & 1;
                    if (M2C_FIELD(var_s1, u8 *, 8) == 1) {
                        func_8002EF6C(var_s1, temp_s2);
                    } else if ((func_8002C83C(temp_s3, M2C_FIELD(D_800D02DC, s32 *, -0x1FEC)) != 0) || (M2C_FIELD(var_s1, s32 *, 0) & 0x10)) {
                        temp_s0_3 = var_s1 + 0x14C;
                        if (M2C_FIELD(var_s1, s32 *, 0x14C) & 8) {
                            func_8002D3E4(M2C_FIELD(var_s1, s32 *, 0x14), M2C_FIELD(var_s1, s32 *, 0x18) + (M2C_FIELD(D_800D02DC, u8 *, -0x1D44) * 0x28), temp_s0_3);
                            func_8002D734(M2C_FIELD(var_s1, s32 *, 0x1C), M2C_FIELD(var_s1, s32 *, 0x20) + (M2C_FIELD(D_800D02DC, u8 *, -0x1D44) * 0x34), temp_s0_3);
                            temp_v0 = M2C_FIELD(var_s1, u16 *, 0x1EC) + 1;
                            M2C_FIELD(var_s1, u16 *, 0x1EC) = temp_v0;
                            if ((temp_v0 & 0xFFFF) == 0x1E) {
                                M2C_FIELD(var_s1, s32 *, 0) = 0;
                            }
                        } else if (M2C_FIELD(var_s1, u32 *, 0x10) & 0x10) {
                            func_8002D104(M2C_FIELD(var_s1, s32 *, 0x14), M2C_FIELD(var_s1, s32 *, 0x18) + (M2C_FIELD(D_800D02DC, u8 *, -0x1D44) * 0x28), M2C_FIELD(var_s1, s32 *, 0x7C), temp_s2);
                            func_8002D260(M2C_FIELD(var_s1, s32 *, 0x1C), M2C_FIELD(var_s1, s32 *, 0x20) + (M2C_FIELD(D_800D02DC, u8 *, -0x1D44) * 0x34), M2C_FIELD(var_s1, s32 *, 0x7C), temp_s2);
                        } else {
                            func_80027BEC(M2C_FIELD(var_s1, s32 *, 0x14), M2C_FIELD(var_s1, s32 *, 0x18) + (M2C_FIELD(D_800D02DC, u8 *, -0x1D44) * 0x28), M2C_FIELD(var_s1, s32 *, 0x7C), temp_s2);
                            func_80027DBC(M2C_FIELD(var_s1, s32 *, 0x1C), M2C_FIELD(var_s1, s32 *, 0x20) + (M2C_FIELD(D_800D02DC, u8 *, -0x1D44) * 0x34), M2C_FIELD(var_s1, s32 *, 0x7C), temp_s2);
                        }
                    }
                    var_a2 = M2C_FIELD(var_s1, s32 *, 0x88);
                    var_a3 = M2C_FIELD(var_s1, s32 *, 0x8C);
                    M2C_FIELD(var_s1, s16 *, 0x44) = (s16) M2C_FIELD(var_s1, s32 *, 0x38);
                    M2C_FIELD(var_s1, s16 *, 0x46) = (s16) M2C_FIELD(var_s1, s32 *, 0x3C);
                    M2C_FIELD(var_s1, s16 *, 0x48) = (s16) M2C_FIELD(var_s1, s32 *, 0x40);
                    M2C_FIELD(var_s1, s16 *, 0x4A) = (s16) M2C_FIELD(var_s1, s32 *, 0x84);
                    M2C_FIELD(var_s1, s16 *, 0x4C) = (s16) var_a2;
                    M2C_FIELD(var_s1, s16 *, 0x4E) = (s16) var_a3;
                    goto block_17;
                }
            } else {
block_17:
                var_v0 = var_s5 < temp_s7;
            }
            var_s1 += 0x1F8;
        } while (var_v0 != 0);
    }
}
