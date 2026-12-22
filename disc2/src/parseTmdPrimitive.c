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

s32 getDebugLevel(void); /* matched callee */
M2C_UNK func_8009883C(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK biosPrintf();              /* extern */
extern M2C_UNK gTmdPrimNameF3L;
extern M2C_UNK gTmdPrimNameG3L;
extern M2C_UNK gTmdPrimNameFT3L;
extern M2C_UNK gTmdPrimNameGT3L;
extern M2C_UNK gTmdPrimNameF3;
extern M2C_UNK gTmdPrimNameG3;
extern M2C_UNK gTmdPrimNameFT3;
extern M2C_UNK gTmdPrimNameGT3;
extern M2C_UNK gTmdPrimNameF4L;
extern M2C_UNK gTmdPrimNameG4L;
extern M2C_UNK gTmdPrimNameFT4L;
extern M2C_UNK gTmdPrimNameGT4L;
extern M2C_UNK gTmdPrimNameF4;
extern M2C_UNK gTmdPrimNameG4;
extern M2C_UNK gTmdPrimNameFT4;
extern M2C_UNK gTmdPrimNameGT4;
extern M2C_UNK gTmdPrimUnsupportedTypeFmt;


/**
 * Parses a single PSX TMD primitive record into the engine's normalized primitive layout, copying
 * color/UV/vertex-index fields based on the primitive type code. Returns the source primitive size in
 * bytes (or 0 for unsupported types).
 */
s32 parseTmdPrimitive(void *srcPrim, void *dstPrim) {
    s32 primCode;
    u32 primCodeMasked;

    func_8009883C(dstPrim, 0, 0x78);
    primCode = M2C_FIELD(srcPrim, s32 *, 0);
    primCodeMasked = primCode & 0xFDFFFFFF;
    M2C_FIELD(dstPrim, s32 *, 0) = primCode;
    switch (primCodeMasked) {
    case 0x20000304:
    case 0x20020304:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameF3L);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0xC);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0xE);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        return 0x10;
    }
    case 0x30000406:
    case 0x30020406:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameG3L);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0xE);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x12);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 0xC);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        return 0x14;
    }
    case 0x24000507:
    case 0x24020507:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameFT3L);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x12);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        return 0x18;
    }
    case 0x34000609:
    case 0x34020609:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameGT3L);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x12);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1A);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 0x18);
        return 0x1C;
    }
    case 0x21010304:
    case 0x21030304:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameF3);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0xC);
        return 0x10;
    }
    case 0x31010506:
    case 0x31030506:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameG3);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 0xA);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 0xE);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x12);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        return 0x18;
    }
    case 0x25010607:
    case 0x25030607:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameFT3);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 0x12);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 0x12);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 0x12);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x18);
        return 0x1C;
    }
    case 0x35010809:
    case 0x35030809:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameGT3);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1C);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1E);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x20);
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 0x12);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 0x14);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 0x15);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 0x16);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 0x18);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 0x19);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 0x1A);
        return 0x24;
    }
    case 0x28000405:
    case 0x28020405:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameF4L);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x10) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x11) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x12) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0xC);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0xE);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x76) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        return 0x14;
    }
    case 0x38000508:
    case 0x38020508:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameG4L);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x10) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x11) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x12) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0xE);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x12);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 0xC);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 0x10);
        M2C_FIELD(dstPrim, u16 *, 0x76) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        return 0x18;
    }
    case 0x2C000709:
    case 0x2C020709:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameFT4L);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u8 *, 0x1E) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 0x1F) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x18);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1A);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1C);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x76) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        return 0x20;
    }
    case 0x3C00080C:
    case 0x3C02080C:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameGT4L);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u8 *, 0x1E) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 0x1F) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1A);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1E);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0x22);
        M2C_FIELD(dstPrim, u16 *, 0x70) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x72) = (u16) M2C_FIELD(srcPrim, u16 *, 0x18);
        M2C_FIELD(dstPrim, u16 *, 0x74) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1C);
        M2C_FIELD(dstPrim, u16 *, 0x76) = (u16) M2C_FIELD(srcPrim, u16 *, 0x20);
        return 0x24;
    }
    case 0x29010305:
    case 0x29030305:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameF4);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x10) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x11) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x12) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 8);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0xC);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0xE);
        return 0x10;
    }
    case 0x39010608:
    case 0x39030608:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameG4);
        }
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 6);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 0xA);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 0xE);
        M2C_FIELD(dstPrim, u8 *, 0x10) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 0x11) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u8 *, 0x12) = (u8) M2C_FIELD(srcPrim, u8 *, 0x12);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x14);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x18);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1A);
        return 0x1C;
    }
    case 0x2D010709:
    case 0x2D030709:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameFT4);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u8 *, 0x1E) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 0x1F) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 0x14);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 0x15);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 0x16);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 0x14);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 0x15);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 0x16);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 0x14);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 0x15);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 0x16);
        M2C_FIELD(dstPrim, u8 *, 0x10) = (u8) M2C_FIELD(srcPrim, u8 *, 0x14);
        M2C_FIELD(dstPrim, u8 *, 0x11) = (u8) M2C_FIELD(srcPrim, u8 *, 0x15);
        M2C_FIELD(dstPrim, u8 *, 0x12) = (u8) M2C_FIELD(srcPrim, u8 *, 0x16);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x18);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1A);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1C);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0x1E);
        return 0x20;
    }
    case 0x3D010A0C:
    case 0x3D030A0C:
    {
        if (getDebugLevel() == 2) {
            biosPrintf(&gTmdPrimNameGT4);
        }
        M2C_FIELD(dstPrim, u16 *, 0x14) = (u16) M2C_FIELD(srcPrim, u16 *, 0xA);
        M2C_FIELD(dstPrim, u16 *, 0x16) = (u16) M2C_FIELD(srcPrim, u16 *, 6);
        M2C_FIELD(dstPrim, u8 *, 0x18) = (u8) M2C_FIELD(srcPrim, u8 *, 4);
        M2C_FIELD(dstPrim, u8 *, 0x19) = (u8) M2C_FIELD(srcPrim, u8 *, 5);
        M2C_FIELD(dstPrim, u8 *, 0x1A) = (u8) M2C_FIELD(srcPrim, u8 *, 8);
        M2C_FIELD(dstPrim, u8 *, 0x1B) = (u8) M2C_FIELD(srcPrim, u8 *, 9);
        M2C_FIELD(dstPrim, u8 *, 0x1C) = (u8) M2C_FIELD(srcPrim, u8 *, 0xC);
        M2C_FIELD(dstPrim, u8 *, 0x1D) = (u8) M2C_FIELD(srcPrim, u8 *, 0xD);
        M2C_FIELD(dstPrim, u8 *, 0x1E) = (u8) M2C_FIELD(srcPrim, u8 *, 0x10);
        M2C_FIELD(dstPrim, u8 *, 0x1F) = (u8) M2C_FIELD(srcPrim, u8 *, 0x11);
        M2C_FIELD(dstPrim, u16 *, 0x68) = (u16) M2C_FIELD(srcPrim, u16 *, 0x24);
        M2C_FIELD(dstPrim, u16 *, 0x6A) = (u16) M2C_FIELD(srcPrim, u16 *, 0x26);
        M2C_FIELD(dstPrim, u16 *, 0x6C) = (u16) M2C_FIELD(srcPrim, u16 *, 0x28);
        M2C_FIELD(dstPrim, u16 *, 0x6E) = (u16) M2C_FIELD(srcPrim, u16 *, 0x2A);
        M2C_FIELD(dstPrim, u8 *, 4) = (u8) M2C_FIELD(srcPrim, u8 *, 0x14);
        M2C_FIELD(dstPrim, u8 *, 5) = (u8) M2C_FIELD(srcPrim, u8 *, 0x15);
        M2C_FIELD(dstPrim, u8 *, 6) = (u8) M2C_FIELD(srcPrim, u8 *, 0x16);
        M2C_FIELD(dstPrim, u8 *, 8) = (u8) M2C_FIELD(srcPrim, u8 *, 0x18);
        M2C_FIELD(dstPrim, u8 *, 9) = (u8) M2C_FIELD(srcPrim, u8 *, 0x19);
        M2C_FIELD(dstPrim, u8 *, 0xA) = (u8) M2C_FIELD(srcPrim, u8 *, 0x1A);
        M2C_FIELD(dstPrim, u8 *, 0xC) = (u8) M2C_FIELD(srcPrim, u8 *, 0x1C);
        M2C_FIELD(dstPrim, u8 *, 0xD) = (u8) M2C_FIELD(srcPrim, u8 *, 0x1D);
        M2C_FIELD(dstPrim, u8 *, 0xE) = (u8) M2C_FIELD(srcPrim, u8 *, 0x1E);
        M2C_FIELD(dstPrim, u8 *, 0x10) = (u8) M2C_FIELD(srcPrim, u8 *, 0x20);
        M2C_FIELD(dstPrim, u8 *, 0x11) = (u8) M2C_FIELD(srcPrim, u8 *, 0x21);
        M2C_FIELD(dstPrim, u8 *, 0x12) = (u8) M2C_FIELD(srcPrim, u8 *, 0x22);
        return 0x2C;
    }
    default:
    {
        biosPrintf(&gTmdPrimUnsupportedTypeFmt, M2C_FIELD(dstPrim, s32 *, 0) & 0xFDFFFFFF);
        return -1;
    }
    }
}
