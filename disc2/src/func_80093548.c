/* identical to func_80093590 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-cdk-psx -O2 -G8, tried by autopilot */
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

s32 func_80090250(void); /* matched callee */
M2C_UNK func_8009883C(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_8009884C();              /* extern */
extern M2C_UNK D_8001276C;
extern M2C_UNK D_80012774;
extern M2C_UNK D_8001277C;
extern M2C_UNK D_80012784;
extern M2C_UNK D_8001278C;
extern M2C_UNK D_80012790;
extern M2C_UNK D_80012794;
extern M2C_UNK D_8001279C;
extern M2C_UNK D_800127A4;
extern M2C_UNK D_800127AC;
extern M2C_UNK D_800127B4;
extern M2C_UNK D_800127BC;
extern M2C_UNK D_800127C4;
extern M2C_UNK D_800127C8;
extern M2C_UNK D_800127CC;
extern M2C_UNK D_800127D4;
extern M2C_UNK D_800127DC;


s32 func_80093548(void *arg0, void *arg1) {
    s32 temp_v0;
    u32 temp_v1;

    func_8009883C(arg1, 0, 0x78);
    temp_v0 = M2C_FIELD(arg0, s32 *, 0);
    temp_v1 = temp_v0 & 0xFDFFFFFF;
    M2C_FIELD(arg1, s32 *, 0) = temp_v0;
    switch (temp_v1) {
    case 0x20000304:
    case 0x20020304:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_8001276C);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0xC);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 8);
        return 0x10;
    }
    case 0x30000406:
    case 0x30020406:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_80012774);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x12);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 0xC);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        return 0x14;
    }
    case 0x24000507:
    case 0x24020507:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_8001277C);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x12);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        return 0x18;
    }
    case 0x34000609:
    case 0x34020609:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_80012784);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x12);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x1A);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 0x18);
        return 0x1C;
    }
    case 0x21010304:
    case 0x21030304:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_8001278C);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0xC);
        return 0x10;
    }
    case 0x31010506:
    case 0x31030506:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_80012790);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0xE);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x12);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        return 0x18;
    }
    case 0x25010607:
    case 0x25030607:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_80012794);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 0x12);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 0x12);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0x12);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x18);
        return 0x1C;
    }
    case 0x35010809:
    case 0x35030809:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_8001279C);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x1C);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x1E);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x20);
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 0x12);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 0x15);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 0x16);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 0x18);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 0x19);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0x1A);
        return 0x24;
    }
    case 0x28000405:
    case 0x28020405:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127A4);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0x10) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x11) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0xC);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x76) = (u16) M2C_FIELD(arg0, u16 *, 8);
        return 0x14;
    }
    case 0x38000508:
    case 0x38020508:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127AC);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0x10) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x11) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x12);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 0xC);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
        M2C_FIELD(arg1, u16 *, 0x76) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        return 0x18;
    }
    case 0x2C000709:
    case 0x2C020709:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127B4);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u8 *, 0x1E) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 0x1F) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x18);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x1A);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0x1C);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x76) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        return 0x20;
    }
    case 0x3C00080C:
    case 0x3C02080C:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127BC);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u8 *, 0x1E) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 0x1F) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x1A);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x1E);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0x22);
        M2C_FIELD(arg1, u16 *, 0x70) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x72) = (u16) M2C_FIELD(arg0, u16 *, 0x18);
        M2C_FIELD(arg1, u16 *, 0x74) = (u16) M2C_FIELD(arg0, u16 *, 0x1C);
        M2C_FIELD(arg1, u16 *, 0x76) = (u16) M2C_FIELD(arg0, u16 *, 0x20);
        return 0x24;
    }
    case 0x29010305:
    case 0x29030305:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127C4);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 0x10) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x11) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 8);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0xC);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
        return 0x10;
    }
    case 0x39010608:
    case 0x39030608:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127C8);
        }
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 6);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0xE);
        M2C_FIELD(arg1, u8 *, 0x10) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 0x11) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 0x12);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x18);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0x1A);
        return 0x1C;
    }
    case 0x2D010709:
    case 0x2D030709:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127CC);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u8 *, 0x1E) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 0x1F) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 0x15);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 0x16);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 0x15);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 0x16);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 0x15);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0x16);
        M2C_FIELD(arg1, u8 *, 0x10) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
        M2C_FIELD(arg1, u8 *, 0x11) = (u8) M2C_FIELD(arg0, u8 *, 0x15);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x18);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x1A);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x1C);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0x1E);
        return 0x20;
    }
    case 0x3D010A0C:
    case 0x3D030A0C:
    {
        if (func_80090250() == 2) {
            func_8009884C(&D_800127D4);
        }
        M2C_FIELD(arg1, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0xA);
        M2C_FIELD(arg1, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 6);
        M2C_FIELD(arg1, u8 *, 0x18) = (u8) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(arg1, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 5);
        M2C_FIELD(arg1, u8 *, 0x1A) = (u8) M2C_FIELD(arg0, u8 *, 8);
        M2C_FIELD(arg1, u8 *, 0x1B) = (u8) M2C_FIELD(arg0, u8 *, 9);
        M2C_FIELD(arg1, u8 *, 0x1C) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
        M2C_FIELD(arg1, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
        M2C_FIELD(arg1, u8 *, 0x1E) = (u8) M2C_FIELD(arg0, u8 *, 0x10);
        M2C_FIELD(arg1, u8 *, 0x1F) = (u8) M2C_FIELD(arg0, u8 *, 0x11);
        M2C_FIELD(arg1, u16 *, 0x68) = (u16) M2C_FIELD(arg0, u16 *, 0x24);
        M2C_FIELD(arg1, u16 *, 0x6A) = (u16) M2C_FIELD(arg0, u16 *, 0x26);
        M2C_FIELD(arg1, u16 *, 0x6C) = (u16) M2C_FIELD(arg0, u16 *, 0x28);
        M2C_FIELD(arg1, u16 *, 0x6E) = (u16) M2C_FIELD(arg0, u16 *, 0x2A);
        M2C_FIELD(arg1, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
        M2C_FIELD(arg1, u8 *, 5) = (u8) M2C_FIELD(arg0, u8 *, 0x15);
        M2C_FIELD(arg1, u8 *, 6) = (u8) M2C_FIELD(arg0, u8 *, 0x16);
        M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 0x18);
        M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 0x19);
        M2C_FIELD(arg1, u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 0x1A);
        M2C_FIELD(arg1, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 0x1C);
        M2C_FIELD(arg1, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 0x1D);
        M2C_FIELD(arg1, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0x1E);
        M2C_FIELD(arg1, u8 *, 0x10) = (u8) M2C_FIELD(arg0, u8 *, 0x20);
        M2C_FIELD(arg1, u8 *, 0x11) = (u8) M2C_FIELD(arg0, u8 *, 0x21);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 0x22);
        return 0x2C;
    }
    default:
    {
        func_8009884C(&D_800127DC, M2C_FIELD(arg1, s32 *, 0) & 0xFDFFFFFF);
        return -1;
    }
    }
}
