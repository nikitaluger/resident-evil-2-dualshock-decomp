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

s32 spuClearReverbWorkArea();
s32 func_8007F358();
s32 func_8007D298();
s16 SsIsEos(s16 arg0, s32 arg1);
void SsSeqStop(s16 arg0);
extern s32 gSystemFlg;
extern u8 D_800D75C0[];
extern u8 D_800DBB70;
extern u16 D_800DCB9C[];
extern u8 D_800DF340;
extern u8 D_800DFADF;
extern u8 D_800D75C2[];

/**
 * Advances BGM fade/stop state machine: ticks per-slot stop timers, fades and stops sequences, then
 * waits for sound system handoff before returning to idle.
 */
void updateBgmFadeState(void) {
    s32 cnt;
    u8 *var_s0;
    s8 *var_s1;
    s8 *base;

    if ((gSystemFlg & 0x2000) == 0) {
        switch (D_800DBB70) {
        case 0:
            if (D_800D75C0[0] >= 6) {
                if (--D_800D75C0[0] == 5) {
                    D_800D75C0[0] = 0;
                    if (SsIsEos(*(s8 *)(D_800D75C0 + 2), 0) != 0) {
                        SsSeqStop(*(s8 *)(D_800D75C0 + 2));
                    }
                }
            }
            if (D_800D75C0[8] >= 6) {
                if (--D_800D75C0[8] == 5) {
                    D_800D75C0[8] = 0;
                    if (SsIsEos(*(s8 *)(D_800D75C0 + 10), 0) != 0) {
                        SsSeqStop(*(s8 *)(D_800D75C0 + 10));
                    }
                }
            }
            if (D_800D75C0[16] >= 6) {
                if (--D_800D75C0[16] == 5) {
                    D_800D75C0[16] = 0;
                    if (SsIsEos(*(s8 *)(D_800D75C0 + 18), 0) != 0) {
                        SsSeqStop(*(s8 *)(D_800D75C0 + 18));
                    }
                }
            }
            break;
        case 1:
            D_800DFADF--;
            if (D_800DF340 == 0x18) {
                D_800DCB9C[0] = (u16)(D_800DCB9C[0] * 98 / 100);
                D_800DCB9C[1] = (u16)(D_800DCB9C[1] * 98 / 100);
                func_8007D298((s16)D_800DCB9C[0], (s16)D_800DCB9C[1]);
            }
            if (D_800DFADF == 1) {
                cnt = 3;
                base = D_800D75C2;
                var_s1 = base + 0x18;
                var_s0 = base + 0x16;
                do {
                    var_s1 -= 8;
                    var_s0 -= 8;
                    cnt--;
                    if (*var_s0 != 0) {
                        *var_s0 = 0;
                        if (SsIsEos(*var_s1, 0) != 0) {
                            SsSeqStop(*var_s1);
                        }
                    }
                } while (cnt != 0);
                if (D_800DF340 == 0x18) {
                    *(u32 *)D_800DCB9C = 0x7F007F;
                    func_8007D298((s16)D_800DCB9C[0], (s16)D_800DCB9C[1]);
                }
                D_800DBB70 = 2;
            }
            break;
        case 2:
            func_8007F358(0);
            while (spuClearReverbWorkArea(3) == -1) {
            }
            D_800DFADF = 0;
            D_800DBB70 = 0;
            break;
        }
    }
}
