extern void *pDoor;
extern s32 gDoorResourceLoadFlag;
extern void *pSce_aot_on;
extern s32 gSystemFlg[];
extern s16 gTimVramXCursor;
extern s16 D_800D4804;
extern s16 D_800D4806;
extern s16 D_800D4808;
extern s16 D_800D480A;
extern s32 D_800D4DFC;
typedef struct { u8 pad0[0x5D4]; s32 *pScd; } BigF;
extern BigF D_800D86E8;
typedef struct { s32 m0; s32 m4; s32 m8; s32 mC; s32 m10; s32 m14; s32 m18; s32 m1C; } Rec1082C;
extern Rec1082C D_8001082C;
typedef struct { u32 m0; u8 pad4[0x20]; s32 m24; } RecD4DD8;
extern RecD4DD8 gDoorWork;
typedef struct { s32 m0; s32 m4; u8 pad8[4]; s32 mC; s32 m10; s32 m14; u8 pad18[0x216]; s16 m22E; u8 pad230[0x18]; s16 m248; } RecC3A80;
void loadDoorTexture(void);
s32 Mapping_tim(s32 arg0);
s32 Mapping_tmd(s32 arg0, s32 *arg1, s32 arg2, s32 arg3);
void startSceneEvent(u8 *pSce, u32 Evt_no);
void setGeomScreen(s32 arg0);
void setLookAtViewMatrix(void *arg0, void *arg1);
void bgSetMode(s32 arg0, s32 arg1);
/**
 * Initializes door model/scene resources: sets up door work pointers and buffers, loads and maps door
 * TIM data, initializes SCE/model work entries, then configures camera and background mode.
 */
void initDoorModelResources(void) {
    Rec1082C buf;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    u16 *var_v1;
    void *pX;
    void *pY;
    buf = D_8001082C;
    gDoorResourceLoadFlag = 1;
    loadDoorTexture();
    pDoor = (void *)0x801BD000;
    var_a2 = 9;
    var_a3 = (s32)&D_800D4DFC;
    var_a1 = 0x801BDDF8;
    gSystemFlg[0] |= 0x02000000;
    do {
        *(s32 *)var_a3 = var_a1;
        var_a3 -= 4;
        var_a2 -= 1;
        var_a1 -= 0x14C;
    } while (var_a2 >= 0);
    var_v1 = (u16 *)gDoorWork.m0;
    if ((u32)(D_800D4DFC + 0x146) >= (u32)var_v1) {
        do {
            *var_v1 = 0;
            var_v1 += 1;
        } while ((u32)(gDoorWork.m24 + 0x146) >= (u32)var_v1);
    }
    gTimVramXCursor = 0x1F15;
    var_a0 = *(s32 *)0x801A1004;
    var_a0 += 0x801A1000;
    *(s32 *)0x801A1004 = var_a0;
    *(s32 *)0x801A1000 += 0x801A1000;
    ((RecC3A80 *)pDoor)->m0 = var_a0;
    Mapping_tim(var_a0);
    pX = pDoor;
    var_a1 = *(s32 *)0x801A1000;
    ((RecC3A80 *)pX)->m4 = var_a1;
    pX = pSce_aot_on;
    if (((u8 *)pX)[0xC] != 0x28) {
        var_a0 = 1;
        var_a2 = 0x15;
        var_a3 = 0x1F;
    } else {
        var_a0 = 1;
        var_a2 = 0;
        var_a3 = 0;
    }
    Mapping_tmd(var_a0, (s32 *)var_a1, var_a2, var_a3);
    var_a2 = 0xA;
    var_a3 = -1;
    var_a1 = (s32)&D_800D86E8;
    gDoorResourceLoadFlag = 0;
    ((RecC3A80 *)pDoor)->mC = 3;
    ((RecC3A80 *)pDoor)->m10 = 0x140;
    ((RecC3A80 *)pDoor)->m14 = 0xF0;
    ((RecC3A80 *)pDoor)->m22E = 0;
    ((RecC3A80 *)pDoor)->m4 = ((RecC3A80 *)pDoor)->m4 + 0xC;
    do {
        ((u8 *)var_a1)[3] = (u8)var_a2;
        ((u8 *)var_a1)[1] = 0;
        ((u8 *)var_a1)[2] = 0;
        ((u8 *)var_a1)[4] = (u8)var_a3;
        ((u8 *)var_a1)[8] = (u8)var_a3;
        var_a1 += 0x174;
    } while (++var_a2 < 0xE);
    D_800D86E8.pScd = (s32 *)0x801A1008;
    startSceneEvent((u8 *)&D_800D86E8, 0);
    setGeomScreen(0x122);
    setLookAtViewMatrix(&buf.m4, &buf.m10);
    bgSetMode(2, 0);
    var_a0 = (s32)pSce_aot_on;
    D_800D4804 = ((u8 *)var_a0)[0xD] & 0xFF7F;
    D_800D4806 = 1;
    var_v1 = (u16 *)pDoor;
    D_800D4808 = ((u8 *)var_a0)[0xD] & 0x80;
    D_800D480A = ((u8 *)var_a0)[0xC];
    *(s16 *)((u8 *)var_v1 + 0x248) = 0;
}
