/* identical to func_80033674 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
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

void bgmFadeSet(u8 arg0, s8 arg1);
void loadTimImage(void *arg0);
void setPolyFt4(void *arg0);
M2C_UNK xaPlaySegment(M2C_UNK arg0, M2C_UNK arg1);
M2C_UNK cdReadSectors(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK *arg3);
M2C_UNK advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, M2C_UNK arg3);
M2C_UNK bgSetMode(M2C_UNK arg0, M2C_UNK arg1);
M2C_UNK initDoorCamera();
M2C_UNK updateCameraOrbitView();
M2C_UNK initVcutArea();
M2C_UNK initViewEntry();
M2C_UNK loadVabSoundBank();
s32 vblankTimer(M2C_UNK arg0);
extern char D_80010AF8[];
extern char D_80010B04[];
extern char D_80010B10[];
extern void *gCurrentActor;
extern s32 gGameTimeOffset;
extern s32 D_800CFB84;
extern s32 D_800CFB88;
extern s32 D_800CFB8C;
extern s32 gSpriteTexPage;
extern void *gMotionWork;
extern s32 gPlayTimeAccum;
extern s32 D_800D4660;
extern s16 gStageNo[];
extern u8 gDoorExMode;
extern s32 D_800D4BE0;
extern s32 D_800D4BE4;
extern s32 D_800D4BE8;
extern s8 gDoorTransitionCnt;
extern s8 gDoorTransitionLen;
extern u8 gDoorFlags;
extern s32 D_800DCBE0;
extern char gDoorTransitionWork[];
extern u8 D_800DCC3C;
extern u8 D_800DCC3D;
extern s16 D_800DCC3E;
extern u8 D_800DCC44;
extern u8 D_800DCC45;
extern s16 D_800DCC46;
extern u8 D_800DCC4C;
extern u8 D_800DCC4D;
extern u8 D_800DCC54;
extern u8 D_800DCC55;
extern s16 gDoorExFt4Timer;
extern s32 D_800DCC34;
extern char g_doorWork[];

/**
 * Initializes the door transition clear/result screen, loading the appropriate clear TIM and stage
 * assets, setting animation and camera state, and configuring the on-screen clear time display.
 */
void initDoorClearScreen(void) {
    s8 *pEm;
    u8 Stage_no;
    s8 *pEx;
    s16 *pStage;
    u32 temp_v0;
    M2C_UNK sndNo;
    M2C_UNK *pSnd;

    pEx = (s8 *)g_doorWork;
    M2C_FIELD(pEx, u8 *, 0x3F) = 0;
    M2C_FIELD(pEx, s32 *, 0x48) = (gPlayTimeAccum - D_800D4660) + vblankTimer(-1) - gGameTimeOffset;
    pEm = (s8 *)gMotionWork;
    gCurrentActor = pEm;

    if (gDoorExMode == 0xFF) {
        M2C_FIELD(pEx, u8 *, 0x3F) |= 0x40;
        M2C_FIELD(pEm, s32 *, 0x14C) = 0x70001;
        advanceAnimationFrame(pEm, M2C_FIELD(pEm, s32 *, 0x180), M2C_FIELD(pEm, s32 *, 0x184), 0x200);
        M2C_FIELD(pEx, s8 *, 0x3D) = 0x78;
        M2C_FIELD(pEx, u8 *, 0x3C) = 0x78;
        temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
        D_800D4BE8 = temp_v0;
        D_800CFB8C = temp_v0;
    } else {
        bgmFadeSet(0x5A, 0x10);
        if ((M2C_FIELD(pEx, u8 *, 0x3F) = (gStageNo[0] != 5)) != 0) {
            sndNo = 0x8C;
            pSnd = (M2C_UNK *)D_80010AF8;
            temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
            D_800D4BE4 = temp_v0;
            D_800CFB88 = temp_v0;
            cdReadSectors(sndNo, 0x80198000, 0, pSnd);
        } else {
            sndNo = 0x8D;
            pSnd = (M2C_UNK *)D_80010B04;
            temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
            D_800D4BE0 = temp_v0;
            D_800CFB84 = temp_v0;
            cdReadSectors(sndNo, 0x80198000, 0, pSnd);
        }
        M2C_FIELD(pEm, s32 *, 0x14C) = 2;
        advanceAnimationFrame(pEm, M2C_FIELD(pEm, s32 *, 0x180), M2C_FIELD(pEm, s32 *, 0x184), 0x100);

        cdReadSectors(0xDC, 0x80190000, 0, (M2C_UNK *)D_80010B10);
        loadVabSoundBank();

        pStage = gStageNo;
        Stage_no = *(u8 *)pStage;
        *pStage = 7;
        xaPlaySegment(0, 0);
        *(u16 *)&gSpriteTexPage = 0x1F15;
        *pStage = Stage_no;
        loadTimImage((void *)0x80190000);
        setPolyFt4(gDoorTransitionWork);

        D_800DCC3C = 0;
        D_800DCC3D = 0;
        D_800DCC44 = 0xD4;
        D_800DCC4D = 0x28;
        D_800DCC55 = 0x28;
        (*(u16 *)&D_800DCC46) = 0x95;
        (*(u16 *)&D_800DCC3E) = 0x7FC0;
        (*(u16 *)&gDoorExFt4Timer) = 0x36;
        D_800DCC45 = 0;
        D_800DCC4C = 0;
        D_800DCC54 = 0xD4;
        D_800DCC34 = 0x2E808080;
        M2C_FIELD(pEx, u8 *, 0x3D) = 0x3C;
        M2C_FIELD(pEx, u8 *, 0x3C) = 0x3C;
    }

    initDoorCamera();
    initVcutArea();
    updateCameraOrbitView();
    initViewEntry();
    bgSetMode(1, 0);
}
