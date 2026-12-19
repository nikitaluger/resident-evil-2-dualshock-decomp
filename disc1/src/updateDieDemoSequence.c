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

void func_801915B8(void); /* matched callee */
M2C_UNK TaskSleep(M2C_UNK);                     /* extern */
M2C_UNK updateDieDemoCamera();                            /* extern */
M2C_UNK func_8019162C();                            /* extern */
M2C_UNK func_80193424(M2C_UNK);                     /* extern */
extern void *pRoom;
extern s32 gSystemFlg;
extern s16 Cut_no;
extern u8 D_800D5300;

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
extern Rec_func_80190FB0_func_801936BC dieDemo;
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
 * Advances one frame of the death-demo (game-over cutscene). It animates the current cut entry (color
 * and timer), waits while the demo is still loading, runs the per-frame setup and camera update, and
 * steps the die-demo frame counter, wrapping at 0xAA and advancing the sequence index.
 */
void updateDieDemoSequence(void) {
    u16 frame;
    void *cutEntry;

    cutEntry = (((Rec_func_80190FB0_D_800CE324 *) pRoom)->m2C) + (Cut_no * 0x28);
    if (gSystemFlg & 0x100) {
        if ((u32) (dieDemo.m1B8 - 6) < 4U) {
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->mA) = 0xFFU;
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->mB) = 0U;
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->mC) = 0U;
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->m26) = 0x4E20U;
        } else if ((u32) (dieDemo.m1B8 - 0xA) < 0xBU) {
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->mA) = (u8) ((((Rec_func_80190FB0_temp_s0 *) cutEntry)->mA) - 0xC);
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->mB) = (u8) ((((Rec_func_80190FB0_temp_s0 *) cutEntry)->mB) + 0xD);
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->mC) = (u8) ((((Rec_func_80190FB0_temp_s0 *) cutEntry)->mC) + 0xD);
            (((Rec_func_80190FB0_temp_s0 *) cutEntry)->m26) = (u16) ((((Rec_func_80190FB0_temp_s0 *) cutEntry)->m26) - 0x4B0);
        }
    }
    if ((s16) dieDemo.m1B8 == 0) {
        if (D_800D5300 != 0) {
            do {
                TaskSleep(1);
            } while (D_800D5300 != 0);
        }
        if ((gSystemFlg & 0x100) && (dieDemo.m1E9 == 0)) {
            func_80193424(0xC68);
            dieDemo.m1E9 = 1U;
        }
        func_801915B8();
    }
    func_8019162C();
    updateDieDemoCamera();
    frame = dieDemo.m1B8 + 1;
    dieDemo.m1B8 = frame;
    if ((s16) frame == 0xAA) {
        dieDemo.m1B4 = 0xA;
        dieDemo.m1EA = 2;
        dieDemo.m1E2 = 0x10;
        dieDemo.m1B8 = 0U;
        dieDemo.m1B6 = (u16) (dieDemo.m1B6 + 1);
    }
    M2C_FIELD(dieDemo.m208, s16 *, 0xEB56) = 1;
    (((Rec_func_80190FB0_temp_s0 *) cutEntry)->m4) = 0x3C;
    (((Rec_func_80190FB0_temp_s0 *) cutEntry)->m5) = 0x3C;
    (((Rec_func_80190FB0_temp_s0 *) cutEntry)->m6) = 0x3C;
}
