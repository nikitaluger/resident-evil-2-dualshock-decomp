/* identical to func_800487D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_UNALIGNED32(expr) (*(u32 *)(void *)&(expr))
#endif

typedef struct { s16 h[5]; } S11010;

u32 func_8002959C(u8 *, u32, u32, u32);
void func_80041070(void *, void *);
void func_80043D08(u8 *);
s32 func_80077318(s32, u32);
M2C_UNK func_8004036C(u8 *, void *);
M2C_UNK func_800410A4(u8 *, s32, void *);
M2C_UNK func_80042340(u8 *, s32, s32);
M2C_UNK func_80042A84(u8 *);
s32 func_80069F54(s32);
M2C_UNK func_8006A0CC(s32, M2C_UNK);
extern S11010 D_80011010;
extern u8 D_800A68A4[];
typedef struct { u8 f0; u8 pad[2]; } Row_D_800A6D7A;
extern Row_D_800A6D7A D_800A6D36[];
extern u8 D_800A6F48[];
extern s32 D_800A6F4C[];
extern s32 D_800A6F98[];
extern M2C_UNK D_800D480C;
extern u16 D_800CFBAE[];

void func_800487B0(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    s16 sp10[5];
    s16 temp_v1;
    s32 temp_a2;
    u8 temp_s1;
    u8 temp_v1_2;
    s32 idx;

    *(S11010 *)sp10 = D_80011010;
    if (M2C_FIELD(arg0, u8 *, 7) == 0) {
        M2C_FIELD(arg0, u8 *, 7) = 1U;
        M2C_FIELD(arg0, s32 *, 0x14C) = (s32) ((&sp10[0])[(u16) M2C_FIELD(arg0, u16 *, 0x154) >> 0xD] + 0x70000);
        D_800CFBAE[0] |= 1;
        ((void (*)(u8*))D_800A6F4C[M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF])(arg0);
        M2C_FIELD(arg0, s32 *, 0x144) = 0;
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
    }
    func_80042340(arg0, M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x198), s32 *, 0x9C8), M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF);
    temp_s1 = M2C_FIELD(arg0, u32 *, 0) >> 0x1D;
    if (func_80077318((s32) &D_800D480C, 0x7EU) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x14D) == 3) {
            M2C_FIELD(arg0, u8 *, 0x14D) = 0xAU;
            M2C_FIELD(arg0, s8 *, 0x14E) = 3;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x14D) != 0) {
        if ((M2C_FIELD(arg0, u8 *, 0x14D) == 3) || (M2C_FIELD(arg0, u8 *, 0x14D) == 6)) {
            if (!(arg3 & 0x40) || (func_80069F54(M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) == 0)) {
                M2C_FIELD(arg0, u8 *, 0x14D) = 0xAU;
                M2C_FIELD(arg0, s8 *, 0x14E) = 3;
            } else {
                goto block_12;
            }
        }
    } else {
block_12:
        do {
        func_80041070(arg0, (u8 *)D_800A68A4 + ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) * 0x18) + (D_800A6F48[temp_s1 & 0xFF] * 8));
        } while (0);
        func_8006A0CC(M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF, 0);
        func_8004036C(arg0, (u8 *) M2C_FIELD(arg0, M2C_UNK **, 0x198) + 0x764);
        func_80043D08(arg0);
    }
    temp_a2 = temp_s1 & 0xFF;
    idx = M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF;
    func_800410A4(arg0, ((idx - 1) << 0x10) | temp_a2, (u8 *)D_800A68A4 + (idx * 0x18) + (D_800A6F48[temp_a2] * 8));
    if (arg3 & 8) {
        M2C_FIELD(arg0, u16 *, 0x76) = (u16) (M2C_FIELD(arg0, u16 *, 0x76) - 8);
    }
    if (arg3 & 2) {
        M2C_FIELD(arg0, u16 *, 0x76) = (u16) (M2C_FIELD(arg0, u16 *, 0x76) + 8);
    }
    if (!(arg3 & 0x100)) {
        if ((D_800A6D36[(M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) - 1].f0 & 0x7F) < (u8) M2C_FIELD(arg0, u8 *, 0x14D)) {
            M2C_FIELD(arg0, s16 *, 6) = 1;
            M2C_FIELD(arg0, s32 *, 0x144) = 0;
            M2C_FIELD(arg0, s16 *, 0x148) = 0;
            return;
        }
    }
    if (func_8002959C(arg0, arg1, arg2, 0x200U) != 0) {
        M2C_FIELD(arg0, s16 *, 6) = 1;
        M2C_FIELD(arg0, s32 *, 0x144) = 0;
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
    }
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x10C);
    if ((temp_v1 != 0) && (temp_v1 < M2C_FIELD(arg0, s16 *, 0x1C2))) {
        temp_v1_2 = M2C_FIELD(arg0, u8 *, 0x14D);
        if ((temp_v1_2 < 6U) && (temp_v1_2 & 1)) {
            func_80042A84(arg0);
        }
    }
    ((void (*)(u8*))D_800A6F98[M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF])(arg0);
}
