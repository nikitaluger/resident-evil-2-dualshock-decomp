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

void Snd_bgm_fade(u8 arg0, s8 arg1);
void Mapping_tim(void *arg0);
void setPolyFT4(void *arg0);
M2C_UNK startCdXaPlayback(M2C_UNK arg0, M2C_UNK arg1);
M2C_UNK CdRead(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK *arg3);
M2C_UNK updateMotionSequence(void *arg0, s32 arg1, s32 arg2, M2C_UNK arg3);
M2C_UNK bgSetMode(M2C_UNK arg0, M2C_UNK arg1);
M2C_UNK doorExRcut();
M2C_UNK updateCameraOrbitView();
M2C_UNK clearDoorWorkArea();
M2C_UNK initDoorCutEntry();
M2C_UNK loadDoorSeVab();
s32 vsyncService(M2C_UNK arg0);
extern char D_80010AF8[];
extern char D_80010B04[];
extern char D_80010B10[];
extern void *gPlayerEm;
extern s32 gLastVsync;
extern s32 gDoorTransitionTimeStage5;
extern s32 gDoorTransitionTimeOtherStage;
extern s32 gDoorTransitionTimeExBattle;
extern s32 gTimVramXCursor;
extern void *pEnemy;
extern s32 gGamePlayTime;
extern s32 gClearTimeStart;
extern s16 Save_stage_no[];
extern u8 gExBattleRandomMask;
extern s32 gDoorTransitionTimeStage5Copy;
extern s32 gDoorTransitionTimeOtherStageCopy;
extern s32 gDoorTransitionTimeExBattleCopy;
extern s8 gDoorTransitionCur;
extern s8 gDoorTransitionMax;
extern u8 gDoorTransitionFlg;
extern s32 D_800DCC28;
extern char Door_ex_mark[];
extern u8 D_800DCC84;
extern u8 D_800DCC85;
extern s16 D_800DCC86;
extern u8 D_800DCC8C;
extern u8 D_800DCC8D;
extern s16 D_800DCC8E;
extern u8 D_800DCC94;
extern u8 D_800DCC95;
extern u8 D_800DCC9C;
extern u8 D_800DCC9D;
extern s16 gDoorFadeLevel;
extern s32 D_800DCC7C;
extern char Dworkext[];

/**
 * Sets up the door transition scene by loading clear/stage assets, initializing camera/object state,
 * configuring door-exit mark sprites, and switching background mode.
 */
void initDoorTransitionScene(void) {
    s8 *pEm;
    u8 Stage_no;
    s8 *pEx;
    s16 *pStage;
    u32 temp_v0;
    M2C_UNK sndNo;
    M2C_UNK *pSnd;

    pEx = (s8 *)Dworkext;
    M2C_FIELD(pEx, u8 *, 0x3F) = 0;
    M2C_FIELD(pEx, s32 *, 0x48) = (gGamePlayTime - gClearTimeStart) + vsyncService(-1) - gLastVsync;
    pEm = (s8 *)pEnemy;
    gPlayerEm = pEm;

    if (gExBattleRandomMask == 0xFF) {
        M2C_FIELD(pEx, u8 *, 0x3F) |= 0x40;
        M2C_FIELD(pEm, s32 *, 0x14C) = 0x70001;
        updateMotionSequence(pEm, M2C_FIELD(pEm, s32 *, 0x180), M2C_FIELD(pEm, s32 *, 0x184), 0x200);
        M2C_FIELD(pEx, s8 *, 0x3D) = 0x78;
        M2C_FIELD(pEx, u8 *, 0x3C) = 0x78;
        temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
        gDoorTransitionTimeExBattleCopy = temp_v0;
        gDoorTransitionTimeExBattle = temp_v0;
    } else {
        Snd_bgm_fade(0x5A, 0x10);
        if ((M2C_FIELD(pEx, u8 *, 0x3F) = (Save_stage_no[0] != 5)) != 0) {
            sndNo = 0x8C;
            pSnd = (M2C_UNK *)D_80010AF8;
            temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
            gDoorTransitionTimeOtherStageCopy = temp_v0;
            gDoorTransitionTimeOtherStage = temp_v0;
            CdRead(sndNo, 0x80198000, 0, pSnd);
        } else {
            sndNo = 0x8D;
            pSnd = (M2C_UNK *)D_80010B04;
            temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
            gDoorTransitionTimeStage5Copy = temp_v0;
            gDoorTransitionTimeStage5 = temp_v0;
            CdRead(sndNo, 0x80198000, 0, pSnd);
        }
        M2C_FIELD(pEm, s32 *, 0x14C) = 2;
        updateMotionSequence(pEm, M2C_FIELD(pEm, s32 *, 0x180), M2C_FIELD(pEm, s32 *, 0x184), 0x100);

        CdRead(0xDC, 0x80190000, 0, (M2C_UNK *)D_80010B10);
        loadDoorSeVab();

        pStage = Save_stage_no;
        Stage_no = *(u8 *)pStage;
        *pStage = 7;
        startCdXaPlayback(0, 0);
        *(u16 *)&gTimVramXCursor = 0x1F15;
        *pStage = Stage_no;
        Mapping_tim((void *)0x80190000);
        setPolyFT4(Door_ex_mark);

        D_800DCC84 = 0;
        D_800DCC85 = 0;
        D_800DCC8C = 0xD4;
        D_800DCC95 = 0x28;
        D_800DCC9D = 0x28;
        (*(u16 *)&D_800DCC8E) = 0x95;
        (*(u16 *)&D_800DCC86) = 0x7FC0;
        (*(u16 *)&gDoorFadeLevel) = 0x36;
        D_800DCC8D = 0;
        D_800DCC94 = 0;
        D_800DCC9C = 0xD4;
        D_800DCC7C = 0x2E808080;
        M2C_FIELD(pEx, u8 *, 0x3D) = 0x3C;
        M2C_FIELD(pEx, u8 *, 0x3C) = 0x3C;
    }

    doorExRcut();
    clearDoorWorkArea();
    updateCameraOrbitView();
    initDoorCutEntry();
    bgSetMode(1, 0);
}
