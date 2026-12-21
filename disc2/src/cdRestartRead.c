/* identical to func_8008CBC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

u8 cdGetStatus(void); /* matched callee */
void * cdGetPos(void); /* matched callee */
u8 func_8008B11C(void); /* matched callee */
s32 dsPosToSector(void *); /* matched callee */
M2C_UNK dsEnqueueCommand(s32, void *, s32, M2C_UNK *, s32); /* extern */
M2C_UNK cdSetSyncCallback(M2C_UNK);                     /* extern */
extern s32 cdReadSector;
extern M2C_UNK func_8008CBFC;

void cdRestartRead(void) {
    s32 temp_s0;
    void *temp_s1;

    cdSetSyncCallback(0);
    cdReadSector = dsPosToSector(cdGetPos());
    temp_s0 = cdGetStatus() & 0xFF;
    temp_s1 = cdGetPos();
    dsEnqueueCommand(temp_s0, temp_s1, func_8008B11C() & 0xFF, &func_8008CBFC, -1);
}
