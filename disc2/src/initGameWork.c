#ifndef M2C_DEFINES
extern u16 gActorClimbFlag[];
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

void resetSceAotTable(void);
extern M2C_UNK gGpuWork;
extern s32 gGameStatusFlag[];
extern s32 gPlayerWork;
extern u16 gGameFlagMask;
extern s32 gDefaultTimer;
extern s32 gCdFadeTarget;
extern s8 gOmLockCount;
extern u8 gCcCtexOld;
extern s8 gObjWorkBase;
extern s32 D_800D8C78;
extern u8 gSceCurModelId;
extern u8 D_800D8C83;
extern u8 gSceCurModelKind;
extern s8 gMizuDivCount;
extern s8 gMizuDivCtr;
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
    resetSceAotTable();
    p_cfbd8 = gGameStatusFlag;
    var_a3 = (s32 *)((u8 *)p_cfbd8 + 0x4D50);
    i = 0x40;
    M2C_FIELD(base, s32 *, 0x868C) = 0;
    gMizuDivCount = 0;
    gMizuDivCtr = 0;
    D_800D8C87 = 0;
    M2C_FIELD(base, s16 *, 0x8646) = -1;
    M2C_FIELD(base, s16 *, 0x8648) = -1;
    M2C_FIELD(base, s16 *, 0x3A0C) = 0;
    M2C_FIELD(base, s16 *, 0x3A0E) = 0;
    gCcCtexOld = 0xFF;
    gSceCurModelId = 0xFF;
    D_800D8C83 = 0xFF;
    gSceCurModelKind = 0xFF;
    D_800D8C8A = 0xFF;
    gOmLockCount = 0;
    gRoomEnemyTypeA = 0;
    gRoomEnemyTypeB = 0;
    gCdFadeTarget = 0x78;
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
