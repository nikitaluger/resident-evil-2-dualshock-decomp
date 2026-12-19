/* identical to func_8003D5F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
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

void func_800152C8(void *arg0, s32 arg1);
void func_80015E7C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80015FE8(void);
s32 func_8001BF10(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
s32 func_8002959C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8003D988(void *arg0, s32 arg1, s32 arg2);
void func_8005C018(s32 arg0, s32 arg1, void *arg2);
extern u8 D_80010EEC[];
extern s32 D_800CFB90[];

void func_8003D610(void *arg0, s32 arg1, s32 arg2) {
    u32 b_tmp;
    u8 mot_no;
    s16 spd_x;
    u8 u_tmp;
    s32 ck_res;
    s8 *pParts;
    u8 backwalk_mot[3] = {0, 9, 9};
    s16 esp_ofs[3];
    s32 *pStatus;
    u32 *pNow;

    switch (M2C_FIELD(arg0, u8 *, 6)) {
    case 0:
        mot_no = backwalk_mot[M2C_FIELD(arg0, s8 *, 0x151)];
        M2C_FIELD(arg0, u8 *, 6) = 1;
        M2C_FIELD(arg0, s32 *, 0x14C) = mot_no + 0x70000;
        pStatus = &D_800CFB90;
        *pStatus &= ~0x80;
        *pStatus &= ~0x40;
        M2C_FIELD(arg0, u8 *, 0x16A) = 0;
        M2C_FIELD(arg0, s8 *, 0x16B) = 0;
        M2C_FIELD(pStatus, u16 *, 0x1E) |= 2;
    case 1:
        if ((M2C_FIELD(arg0, s8 *, 0x16B) == 0) && (M2C_FIELD(arg0, s8 *, 0x151) == 0)) {
            ck_res = func_8003D988(arg0, 0x1388, 0x320);
            if (ck_res != 0) {
                if (M2C_FIELD(arg0, s8 *, 0x16A) == 0) {
                    u_tmp = M2C_FIELD(arg0, u8 *, 0x14D);
                    M2C_FIELD(arg0, u8 *, 0x14C) = 1;
                    M2C_FIELD(arg0, u8 *, 0x16A) = 1;
                    M2C_FIELD(arg0, u8 *, 0x14E) = 7;
                    M2C_FIELD(arg0, u8 *, 0x14D) = 0;
                    func_80015E7C(arg0, arg1, arg2, 0);
                    M2C_FIELD(arg0, u8 *, 0x14D) = u_tmp;
                    func_80015E7C(arg0, arg1, arg2, 0);
                }
            } else if (M2C_FIELD(arg0, s8 *, 0x16A) != 0) {
                b_tmp = M2C_FIELD(arg0, u8 *, 0x14D);
                M2C_FIELD(arg0, u8 *, 0x14C) = 0;
                M2C_FIELD(arg0, u8 *, 0x16A) = 0;
                M2C_FIELD(arg0, u8 *, 0x14E) = 7;
                M2C_FIELD(arg0, u8 *, 0x14D) = 0;
                u_tmp = (u8)(b_tmp / 7) * 7;
                func_80015E7C(arg0, arg1, arg2, 0);
                M2C_FIELD(arg0, u8 *, 0x14D) = u_tmp;
                func_80015E7C(arg0, arg1, arg2, 0);
            }
            M2C_FIELD(arg0, s8 *, 0x16B) = 0xF;
        }
        M2C_FIELD(arg0, s8 *, 0x16B) = M2C_FIELD(arg0, s8 *, 0x16B) - 1;
        func_80015E7C(arg0, arg1, arg2, 0);
        func_8002959C(arg0, arg1, arg2, 0x200);
        pNow = (u32 *)M2C_FIELD(arg0, s32 *, 0x178);
        if ((*pNow & 0x4000) != 0) {
            func_8005C018(0, (((*pNow & 0x2000)) >> 0xD) * 3 + 4, arg0);
            D_800CFBAE[0] |= 2;
        }
        if ((M2C_FIELD(arg0, s16 *, 0x10C) != 0) && ((M2C_FIELD(arg0, u8 *, 0x14D) & 1) != 0)) {
            pParts = (s8 *)M2C_FIELD(arg0, s32 *, 0x198);
            esp_ofs[0] = 0;
            esp_ofs[1] = 0x12C;
            esp_ofs[2] = 0;
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(pParts, s32 *, 0x7C4) + 0x12C)) {
                func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), pParts + 0x7AC, esp_ofs);
            }
            pParts = (s8 *)M2C_FIELD(arg0, s32 *, 0x198);
            if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(pParts, s32 *, 0x9C8) + 0x12C)) {
                func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(arg0, s16 *, 0x76), pParts + 0x9B0, esp_ofs);
            }
        }
        break;
    }
    if (M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(arg0, s16 *, 0x1C2) - 0x1F4)) {
        spd_x = M2C_FIELD(arg0, s16 *, 0x144);
        M2C_FIELD(arg0, s16 *, 0x144) = spd_x - spd_x / 3;
    }
    func_800152C8(arg0, 0);
}
