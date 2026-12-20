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

void DrawSync(s32);
s32 OpenTIM(s32);
s32 ReadTIM(s32);
M2C_UNK LoadImage(void *, s32);
extern u8 gTimVramXCursor[];
extern u8 gTimClutYCursor;

/**
 * Uploads a TIM image to VRAM at the next free texture-page position tracked by gTimVramXCursor, then
 * uploads its palette and the secondary palette block at timAddr+0x10220 below the CLUT area,
 * advancing both cursors and waiting for the GPU.
 */
void uploadTim(s32 timAddr) {
    u8 timImage[0x18];
    s16 *pImageRect;
    s16 imageX;
    s16 imageWidth;
    s16 imageXWrapped;
    s32 widthRounded;
    void *pTim;
    void *pClutRect;
    s32 clutData;

    OpenTIM(timAddr);
    pTim = ReadTIM((s32) timImage);
    pImageRect = M2C_FIELD(pTim, s16 **, 0xC);
    imageX = gTimVramXCursor[0] << 6;
    if ((u8) gTimVramXCursor[0] >= 0x10U) {
        imageXWrapped = imageX - 0x400;
    } else {
        imageXWrapped = imageX;
    }
    M2C_FIELD(pImageRect, s16 *, 0) = imageXWrapped;
    M2C_FIELD(M2C_FIELD(pTim, M2C_UNK **, 0xC), s16 *, 2) = (s16) (((u8) gTimVramXCursor[0] >= 0x10U) << 8);
    LoadImage(M2C_FIELD(pTim, M2C_UNK **, 0xC), M2C_FIELD(pTim, s32 *, 0x10));
    imageWidth = M2C_FIELD(M2C_FIELD(pTim, M2C_UNK **, 0xC), s16 *, 4);
    widthRounded = imageWidth + 0x3F;
    if (widthRounded < 0) {
        widthRounded = imageWidth + 0x7E;
    }
    gTimVramXCursor[0] += widthRounded >> 6;
    if (M2C_FIELD(pTim, s32 *, 8) != 0) {
        M2C_FIELD(M2C_FIELD(pTim, M2C_UNK **, 4), s16 *, 2) = (s16) (gTimClutYCursor + 0x1E0);
        LoadImage(M2C_FIELD(pTim, M2C_UNK **, 4), M2C_FIELD(pTim, s32 *, 8));
        gTimClutYCursor += M2C_FIELD(M2C_FIELD(pTim, M2C_UNK **, 4), u8 *, 6);
    }
    pClutRect = M2C_FIELD(pTim, M2C_UNK **, 4);
    M2C_FIELD(pClutRect, u16 *, 2) = (u16) (M2C_FIELD(pClutRect, u16 *, 2) + 1);
    clutData = timAddr + 0x10220;
    M2C_FIELD(pTim, s32 *, 8) = clutData;
    LoadImage(M2C_FIELD(pTim, M2C_UNK **, 4), clutData);
    DrawSync(0);
}
