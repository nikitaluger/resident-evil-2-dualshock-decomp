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

M2C_UNK func_80014058();                            /* extern */
M2C_UNK updateDoorModels();                            /* extern */
M2C_UNK MessPrint(M2C_UNK, M2C_UNK, void *, M2C_UNK); /* extern */
M2C_UNK TaskSleep(M2C_UNK);                     /* extern */
extern s8 D_8009A42C[];
extern u16 D_8009A468;
extern void *pDoor;
extern s32 gSystemFlg;
extern void *D_800D4DD8;
extern u8 D_800D86E9;
extern s8 gMainVloop;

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
extern Rec_func_80013EB4_D_800CFBD8 gStatusFlags;
typedef struct {
    char pad0[0x22E];
    u16 m22E;
} Rec_func_80013EB4_D_800C3A80;
typedef struct {
    u16 m0;
    u16 m2;
} Rec_func_80013EB4_D_8009A46A;
extern Rec_func_80013EB4_D_8009A46A D_8009A46A;

void func_80013EB4(void) {
    s16 temp_v1;

    if (gSystemFlg & 0x10000) {
        do {
            TaskSleep(1);
        } while (gSystemFlg & 0x10000);
    }
    if (!((((Rec_func_80013EB4_D_800D4DD8 *) D_800D4DD8)->m144) & 0x8000)) {
        gMainVloop = 0;
    }
    if (D_800D86E9 != 0) {
        do {
            if (!(gStatusFlags.m0 & 0x20000)) {
                gStatusFlags.m4C2E = 0;
            }
            func_80014058();
            updateDoorModels();
            if ((u32) ((((Rec_func_80013EB4_D_800C3A80 *) pDoor)->m22E) - 0x29) < 0xDBU) {
                if (gStatusFlags.m4C32 == 0x32) {
                    MessPrint(0x20, 0xC8, D_8009A468 + D_8009A42C, 0x4000);
                }
                if (gStatusFlags.m4C32 == 0x34) {
                    MessPrint(0x20, 0xB8, D_8009A46A.m0 + D_8009A42C, 0x4000);
                    MessPrint(0x20, 0xC8, D_8009A46A.m2 + D_8009A42C, 0x4000);
                }
            }
            (((Rec_func_80013EB4_D_800C3A80 *) pDoor)->m22E) = (u16) ((((Rec_func_80013EB4_D_800C3A80 *) pDoor)->m22E) + 1);
            TaskSleep(1);
        } while (D_800D86E9 != 0);
    }
}
