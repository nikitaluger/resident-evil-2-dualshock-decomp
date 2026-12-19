#ifndef M2C_DEFINES
extern u16 D_800CFBAE[];
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

void func_80053098(void);
extern M2C_UNK D_800CC1A0;
extern s32 D_800CFB90[];
extern s32 D_800CFBB0;
extern u16 D_800CFCBE;
extern s32 D_800CFDD4;
extern s32 D_800D5B08;
extern s8 D_800D74EA;
extern u8 D_800D74EB;
extern s8 D_800D7820;
extern s32 D_800D8C78;
extern u8 D_800D8C82;
extern u8 D_800D8C83;
extern u8 D_800D8C84;
extern s8 D_800D8C85;
extern s8 D_800D8C86;
extern s8 D_800D8C87;
extern s8 D_800D8C88;
extern s8 D_800D8C89;
extern u8 D_800D8C8A;

void func_80052F14(void) {
    u8 *base;
    u8 *var_v1;
    s32 *var_a3;
    s32 *p_cfbd8;
    u32 i;

    base = (u8 *)&D_800CC1A0;
    for (i = 0; i < 10U; i++) {
        var_v1 = (u8 *)&D_800D7820 + i * 0x174;
        M2C_FIELD(var_v1, u8 *, -5) = i;
        M2C_FIELD(var_v1, s8 *, -7) = 0;
        M2C_FIELD(var_v1, s8 *, -6) = 0;
        M2C_FIELD(var_v1, s8 *, -4) = -1;
        M2C_FIELD(var_v1, s8 *, 0) = -1;
    }
    func_80053098();
    p_cfbd8 = D_800CFB90;
    var_a3 = (s32 *)((u8 *)p_cfbd8 + 0x4D50);
    i = 0x40;
    M2C_FIELD(base, s32 *, 0x868C) = 0;
    D_800D8C85 = 0;
    D_800D8C86 = 0;
    D_800D8C87 = 0;
    M2C_FIELD(base, s16 *, 0x8646) = -1;
    M2C_FIELD(base, s16 *, 0x8648) = -1;
    M2C_FIELD(base, s16 *, 0x3A0C) = 0;
    M2C_FIELD(base, s16 *, 0x3A0E) = 0;
    D_800D74EB = 0xFF;
    D_800D8C82 = 0xFF;
    D_800D8C83 = 0xFF;
    D_800D8C84 = 0xFF;
    D_800D8C8A = 0xFF;
    D_800D74EA = 0;
    D_800D8C88 = 0;
    D_800D8C89 = 0;
    D_800D5B08 = 0x78;
    *p_cfbd8 &= ~0x800;
    *p_cfbd8 &= ~0x400;
    D_800D8C78 = D_800CFDD4;
    do {
        *var_a3 = -1;
        i -= 1;
        var_a3 += 1;
    } while (i != 0);
    if ((*(s32 *)((s8 *)D_800CFBAE + 0x2)) & 0x400) {
        (*(s32 *)((s8 *)D_800CFBAE + 0x2)) &= ~0x400;
    }
    D_800CFCBE &= 0xFFF;
}
