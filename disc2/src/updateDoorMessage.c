/* identical to updateDoorMessage in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

M2C_UNK runSceneTaskUpdates();                            /* extern */
M2C_UNK updateDoorModels();                            /* extern */
M2C_UNK drawMessageText(M2C_UNK, M2C_UNK, void *, M2C_UNK); /* extern */
M2C_UNK taskSleep(M2C_UNK);                     /* extern */
extern s8 g_messageText[];
extern u16 g_doorMsgLine1Ofs;
extern void *gDoor;
extern s32 gSysFlag;
extern void *g_pDoorWork;
extern u8 g_doorMsgActive;
extern s8 gStatusScreenBgFlag;

typedef struct {
    char pad0[0x144];
    u16 m144;
} Rec_func_80013EB4_D_800D4DD8;
typedef struct {
    s32 m0;
    char pad4[0x4C2A];
    s16 m4C2E;
    char pad4C30[0x2];
    s16 m4C32;
} Rec_func_80013EB4_D_800CFBD8;
extern Rec_func_80013EB4_D_800CFBD8 gGameStatusFlag;
typedef struct {
    char pad0[0x22E];
    u16 m22E;
} Rec_func_80013EB4_D_800C3A80;
typedef struct {
    u16 m0;
    u16 m2;
} Rec_func_80013EB4_D_8009A46A;
extern Rec_func_80013EB4_D_8009A46A gDoorMsgOfs;

/**
 * Per-frame door-message task: waits while the game is paused, keeps the status background flag in
 * sync with the door work, then while the message flag is set runs the status tasks, updates the door
 * models, draws the one- or two-line door message at its scripted step, advances the door counter and
 * sleeps a frame.
 */
void updateDoorMessage(void) {
    s16 temp_v1;

    if (gSysFlag & 0x10000) {
        do {
            taskSleep(1);
        } while (gSysFlag & 0x10000);
    }
    if (!((((Rec_func_80013EB4_D_800D4DD8 *) g_pDoorWork)->m144) & 0x8000)) {
        gStatusScreenBgFlag = 0;
    }
    if (g_doorMsgActive != 0) {
        do {
            if (!(gGameStatusFlag.m0 & 0x20000)) {
                gGameStatusFlag.m4C2E = 0;
            }
            runSceneTaskUpdates();
            updateDoorModels();
            if ((u32) ((((Rec_func_80013EB4_D_800C3A80 *) gDoor)->m22E) - 0x29) < 0xDBU) {
                if (gGameStatusFlag.m4C32 == 0x32) {
                    drawMessageText(0x20, 0xC8, g_doorMsgLine1Ofs + g_messageText, 0x4000);
                }
                if (gGameStatusFlag.m4C32 == 0x34) {
                    drawMessageText(0x20, 0xB8, gDoorMsgOfs.m0 + g_messageText, 0x4000);
                    drawMessageText(0x20, 0xC8, gDoorMsgOfs.m2 + g_messageText, 0x4000);
                }
            }
            (((Rec_func_80013EB4_D_800C3A80 *) gDoor)->m22E) = (u16) ((((Rec_func_80013EB4_D_800C3A80 *) gDoor)->m22E) + 1);
            taskSleep(1);
        } while (g_doorMsgActive != 0);
    }
}
