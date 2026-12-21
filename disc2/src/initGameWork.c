#ifndef M2C_DEFINES
extern u16 gActorClimbFlag[];
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

void func_80053098(void);
extern M2C_UNK gGpuWork;
extern s32 gStatusFlag[];
extern s32 gPlayerWork;
extern u16 gGameFlagMask;
extern s32 gDefaultTimer;
extern s32 gInitValue0x78;
extern s8 g_omLockCount;
extern u8 D_800D74EB;
extern s8 gObjWorkBase;
extern s32 D_800D8C78;
extern u8 D_800D8C82;
extern u8 D_800D8C83;
extern u8 D_800D8C84;
extern s8 gMizuDivCount;
extern s8 D_800D8C86;
extern s8 D_800D8C87;
extern s8 gRoomEnemyTypeA;
extern s8 gRoomEnemyTypeB;
extern u8 D_800D8C8A;

/* Initializes object-work arrays, clears status/game flags, and resets counters at game start. */ void initGameWork(void) {
    u8 *base;
    u8 *var_v1;
    s32 *var_a3;
    s32 *p_cfbd8;
    u32 i;

    base = (u8 *)&gGpuWork;
    for (i = 0; i < 10U; i++) {
        var_v1 = (u8 *)&gObjWorkBase + i * 0x174;
        M2C_FIELD(var_v1, u8 *, -5) = i;
        M2C_FIELD(var_v1, s8 *, -7) = 0;
        M2C_FIELD(var_v1, s8 *, -6) = 0;
        M2C_FIELD(var_v1, s8 *, -4) = -1;
        M2C_FIELD(var_v1, s8 *, 0) = -1;
    }
    func_80053098();
    p_cfbd8 = gStatusFlag;
    var_a3 = (s32 *)((u8 *)p_cfbd8 + 0x4D50);
    i = 0x40;
    M2C_FIELD(base, s32 *, 0x868C) = 0;
    gMizuDivCount = 0;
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
    g_omLockCount = 0;
    gRoomEnemyTypeA = 0;
    gRoomEnemyTypeB = 0;
    gInitValue0x78 = 0x78;
    *p_cfbd8 &= ~0x800;
    *p_cfbd8 &= ~0x400;
    D_800D8C78 = gDefaultTimer;
    do {
        *var_a3 = -1;
        i -= 1;
        var_a3 += 1;
    } while (i != 0);
    if ((*(s32 *)((s8 *)gActorClimbFlag + 0x2)) & 0x400) {
        (*(s32 *)((s8 *)gActorClimbFlag + 0x2)) &= ~0x400;
    }
    gGameFlagMask &= 0xFFF;
}
