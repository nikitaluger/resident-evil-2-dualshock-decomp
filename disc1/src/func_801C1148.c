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

void func_80031FE4(void); /* matched callee */
M2C_UNK bgSetMode(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8003210C(M2C_UNK);                     /* extern */
M2C_UNK closeBgmAndVabs();                            /* extern */
M2C_UNK Snd_bgm_fade(M2C_UNK, M2C_UNK);            /* extern */
extern u8 D_800CFC00;
extern s8 gBgLoadActive;
extern s8 gSelectMenuState;
extern M2C_UNK buildSaveSlotIndex;

void func_801C1148(void) {
    Snd_bgm_fade(0x1E, 0x18);
    closeBgmAndVabs();
    D_800CFC00 = *((s8 *)((s8 *)&buildSaveSlotIndex + 0x86 + (gSelectMenuState * 0x14)));
    bgSetMode(2, 0);
    bgSetMode(1, 0);
    gBgLoadActive = 0;
    func_8003210C(0);
    func_80031FE4();
}
