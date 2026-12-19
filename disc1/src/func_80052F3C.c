#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

void func_800530C0(void);
extern M2C_UNK gGame;
extern s32 gStatusFlags[];
extern s32 D_800CFBF8;
extern u16 D_800CFD06;
extern s32 D_800CFE1C;
extern s32 D_800D5B50;
extern s8 D_800D7532;
extern u8 D_800D7533;
extern s8 D_800D7868;
extern s32 D_800D8CC0;
extern u8 D_800D8CCA;
extern u8 D_800D8CCB;
extern u8 D_800D8CCC;
extern s8 gMizuDivMax;
extern s8 D_800D8CCE;
extern s8 D_800D8CCF;
extern s8 D_800D8CD0;
extern s8 D_800D8CD1;
extern u8 D_800D8CD2;

void func_80052F3C(void) {
    u8 *base;
    u8 *var_v1;
    s32 *var_a3;
    s32 *p_cfbd8;
    u32 i;

    base = (u8 *)&gGame;
    for (i = 0; i < 10U; i++) {
        var_v1 = (u8 *)&D_800D7868 + i * 0x174;
        M2C_FIELD(var_v1, u8 *, -5) = i;
        M2C_FIELD(var_v1, s8 *, -7) = 0;
        M2C_FIELD(var_v1, s8 *, -6) = 0;
        M2C_FIELD(var_v1, s8 *, -4) = -1;
        M2C_FIELD(var_v1, s8 *, 0) = -1;
    }
    func_800530C0();
    p_cfbd8 = gStatusFlags;
    var_a3 = (s32 *)((u8 *)p_cfbd8 + 0x4D50);
    i = 0x40;
    M2C_FIELD(base, s32 *, 0x868C) = 0;
    gMizuDivMax = 0;
    D_800D8CCE = 0;
    D_800D8CCF = 0;
    M2C_FIELD(base, s16 *, 0x8646) = -1;
    M2C_FIELD(base, s16 *, 0x8648) = -1;
    M2C_FIELD(base, s16 *, 0x3A0C) = 0;
    M2C_FIELD(base, s16 *, 0x3A0E) = 0;
    D_800D7533 = 0xFF;
    D_800D8CCA = 0xFF;
    D_800D8CCB = 0xFF;
    D_800D8CCC = 0xFF;
    D_800D8CD2 = 0xFF;
    D_800D7532 = 0;
    D_800D8CD0 = 0;
    D_800D8CD1 = 0;
    D_800D5B50 = 0x78;
    *p_cfbd8 &= ~0x800;
    *p_cfbd8 &= ~0x400;
    D_800D8CC0 = D_800CFE1C;
    do {
        *var_a3 = -1;
        i -= 1;
        var_a3 += 1;
    } while (i != 0);
    if ((*(s32 *)((s8 *)Room_player_flg + 0x2)) & 0x400) {
        (*(s32 *)((s8 *)Room_player_flg + 0x2)) &= ~0x400;
    }
    D_800CFD06 &= 0xFFF;
}
