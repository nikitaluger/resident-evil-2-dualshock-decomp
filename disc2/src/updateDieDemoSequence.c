/* adapted from similar verified C in updateDieDemoSequence in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

void initDieDemoDisplay(void); /* matched callee */
M2C_UNK taskSleep(M2C_UNK);                     /* extern */
M2C_UNK updateDiedemoCamera();                            /* extern */
M2C_UNK renderDieDemoFrame();                            /* extern */
M2C_UNK openDieDemoVab(M2C_UNK);                     /* extern */
extern void *gRoomWork;
extern s32 gSysFlag;
extern s16 gViewIndex;
extern u8 gCd;

typedef struct {
    char pad0[0x2C];
    s32 m2C;
} Rec_func_80190FB0_D_800CE324;
typedef struct {
    char pad0[0x1B4];
    s16 m1B4;
    u16 m1B6;
    u16 m1B8;
    char pad1BA[0x28];
    s16 m1E2;
    char pad1E4[0x5];
    u8 m1E9;
    s16 m1EA;
    char pad1EC[0x1C];
    void *m208;
} Rec_func_80190FB0_func_801936BC;
extern Rec_func_80190FB0_func_801936BC gDiedemoCamera;
typedef struct {
    char pad0[0x4];
    s8 m4;
    s8 m5;
    s8 m6;
    char pad7[0x3];
    u8 mA;
    u8 mB;
    u8 mC;
    char padD[0x19];
    u16 m26;
} Rec_func_80190FB0_temp_s0;

/**
 * One frame of death-demo playback: fades a per-view colour/timer record in over the first frames of a
 * cut, on the first frame waits for the CD, loads the demo display and its sound bank, renders and
 * updates the camera, then advances the cut frame counter and wraps to the next camera cut after 170
 * frames.
 */
void updateDieDemoSequence(void) {
    u16 frame;
    void *viewWork;

    viewWork = (((Rec_func_80190FB0_D_800CE324 *) gRoomWork)->m2C) + (gViewIndex * 0x28);
    if (gSysFlag & 0x100) {
        if ((u32) (gDiedemoCamera.m1B8 - 6) < 4U) {
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->mA) = 0xFFU;
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->mB) = 0U;
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->mC) = 0U;
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->m26) = 0x4E20U;
        } else if ((u32) (gDiedemoCamera.m1B8 - 0xA) < 0xBU) {
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->mA) = (u8) ((((Rec_func_80190FB0_temp_s0 *) viewWork)->mA) - 0xC);
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->mB) = (u8) ((((Rec_func_80190FB0_temp_s0 *) viewWork)->mB) + 0xD);
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->mC) = (u8) ((((Rec_func_80190FB0_temp_s0 *) viewWork)->mC) + 0xD);
            (((Rec_func_80190FB0_temp_s0 *) viewWork)->m26) = (u16) ((((Rec_func_80190FB0_temp_s0 *) viewWork)->m26) - 0x4B0);
        }
    }
    if ((s16) gDiedemoCamera.m1B8 == 0) {
        if (gCd != 0) {
            do {
                taskSleep(1);
            } while (gCd != 0);
        }
        if ((gSysFlag & 0x100) && (gDiedemoCamera.m1E9 == 0)) {
            openDieDemoVab(0xC68);
            gDiedemoCamera.m1E9 = 1U;
        }
        initDieDemoDisplay();
    }
    renderDieDemoFrame();
    updateDiedemoCamera();
    frame = gDiedemoCamera.m1B8 + 1;
    gDiedemoCamera.m1B8 = frame;
    if ((s16) frame == 0xAA) {
        gDiedemoCamera.m1B4 = 0xA;
        gDiedemoCamera.m1EA = 2;
        gDiedemoCamera.m1E2 = 0x10;
        gDiedemoCamera.m1B8 = 0U;
        gDiedemoCamera.m1B6 = (u16) (gDiedemoCamera.m1B6 + 1);
    }
    M2C_FIELD(gDiedemoCamera.m208, s16 *, 0xEB56) = 1;
    (((Rec_func_80190FB0_temp_s0 *) viewWork)->m4) = 0x3C;
    (((Rec_func_80190FB0_temp_s0 *) viewWork)->m5) = 0x3C;
    (((Rec_func_80190FB0_temp_s0 *) viewWork)->m6) = 0x3C;
}
