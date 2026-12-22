/* identical to func_8005478C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void changeCameraView(u16 arg0);
extern s32 gGameStatusFlag[];
extern u8 gBgChangeFlag;

/**
 * SCE command that reads a view/camera-cut parameter from the script stream, applies it via
 * changeCameraView, updates status flags, and optionally clears the background-change flag.
 */
s32 sceSetCameraView(void *sce) {
    u32 viewParam;
    s32 *statusFlags;

    statusFlags = gGameStatusFlag;
    *statusFlags |= 0x100;
    viewParam = M2C_FIELD(M2C_FIELD(sce, u8 **, 0x1C), u8 *, 1);
    changeCameraView(viewParam & 0x7F);
    *statusFlags |= 0x100000;
    if ((viewParam & 0x80) != 0) {
        gBgChangeFlag = 0;
    }
    M2C_FIELD(sce, u8 **, 0x1C) = M2C_FIELD(sce, u8 **, 0x1C) + 2;
    return 1;
}
