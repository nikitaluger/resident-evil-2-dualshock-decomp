/* identical to Move_poly_eff2 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 getTPage(s32, s32, s32, s32);
s32 computeClut(s32, s32);
void setSemiTrans(void *, s32);
s32 randByte();
void ApplyMatrix(u16 *, u16 *, u16 *);
void RotMatrix(u8 *, u16 *);
extern u8 g_polyEffectWork[];
extern s8 D_800C4302;
extern s32 doorSoundPos;
extern s32 gPlayerPosY;
extern s32 gPlayerPosZ;
extern u16 gPlayerCdirY;
extern u16 g_polyEffect[];

/**
 * Effect polygon setup: fills the texture page, CLUT, UV and colour fields of eight effect polygons
 * (semi-transparent), then rebuilds their vertices around the player, rotating a short vector by the
 * player's facing plus a random jitter. It runs one initialisation pass and then a per-frame update
 * pass, driven by the effect state flags.
 */
void movePolyEffect2(void) {
    u16 vecIn[4];
    u16 vecOut[4];
    u16 pos[4];
    u16 mat[32];
    u16 *matrixPtr;
    u8 *effectFlags;
    s32 rowsLeft;
    u16 *fieldPtr;
    u16 *quadPtr;
    u16 *polyPtr;
    s32 uv0;
    s32 uv1;
    s32 quadSize;
    u16 randOfs;

    rowsLeft = 8;
    polyPtr = g_polyEffect;
    effectFlags = g_polyEffectWork;
    effectFlags[0] = 1;
    if (D_800C4302 != 0) {
        if (D_800C4302 == 1) {
            goto block_6;
        }
        return;
    }
    uv0 = 0x20;
    uv1 = 0xA0;
    fieldPtr = (u16 *) ((s8 *) polyPtr + 0x104);
    __repair_rows: {
        M2C_FIELD(fieldPtr, s8 *, 2) = 1;
        setSemiTrans((s8 *) polyPtr + 0x30, 1);
        setSemiTrans((s8 *) polyPtr + 0x64, 1);
        setSemiTrans((s8 *) polyPtr + 0x98, 1);
        setSemiTrans((s8 *) polyPtr + 0xCC, 1);
        M2C_FIELD(fieldPtr, s16 *, -0xBA) = getTPage(2, 0, 0x40, 0xF0);
        M2C_FIELD(fieldPtr, s16 *, -0xC6) = computeClut(0, 0x1E2);
        M2C_FIELD(fieldPtr, s16 *, -0x86) = getTPage(2, 0, 0x40, 0);
        M2C_FIELD(fieldPtr, s16 *, -0x92) = computeClut(0, 0x1E2);
        M2C_FIELD(fieldPtr, u8 *, -0xC8) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0xC7) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0xBC) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0xBB) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0xB0) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0xAF) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0xA4) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0xA3) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x94) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x93) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x88) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x87) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x7C) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x7B) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x70) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x6F) = uv1;
        M2C_FIELD(fieldPtr, s16 *, -0x52) = getTPage(2, 0, 0, 0xF0);
        M2C_FIELD(fieldPtr, s16 *, -0x5E) = computeClut(0, 0x1E2);
        M2C_FIELD(fieldPtr, s16 *, -0x1E) = getTPage(2, 0, 0, 0);
        M2C_FIELD(fieldPtr, s16 *, -0x2A) = computeClut(0, 0x1E2);
        M2C_FIELD(fieldPtr, u8 *, -0x60) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x5F) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x54) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x53) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x48) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x47) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x3C) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x3B) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x2C) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x2B) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x20) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -0x1F) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x14) = uv0;
        M2C_FIELD(fieldPtr, u8 *, -0x13) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -8) = uv1;
        M2C_FIELD(fieldPtr, u8 *, -7) = uv1;
        M2C_FIELD(fieldPtr, s16 *, -4) = 0;
        M2C_FIELD(fieldPtr, s16 *, -2) = 0;
        M2C_FIELD(fieldPtr, u16 *, 0) = 0;
        fieldPtr += 148;
        polyPtr += 148;
        rowsLeft -= 1;
    }
if (rowsLeft != 0) goto __repair_rows;
    effectFlags[2] = 1;
    rowsLeft = 8;
block_6:
    quadSize = 0x226;
    pos[0] = (u16) doorSoundPos;
    matrixPtr = mat;
    quadPtr = (u16 *) ((s8 *) polyPtr + 0x1C);
    pos[1] = gPlayerPosY - 0x7D0;
    pos[2] = (u16) gPlayerPosZ;
    __repair_rows_: {
        rowsLeft -= 1;
        randOfs = (randByte() & 0x7F) - 0x40;
        M2C_FIELD(quadPtr, s16 *, 0xE6) = (s16) (gPlayerCdirY + randOfs);
        RotMatrix((u8 *) polyPtr + 0x100, matrixPtr);
        vecIn[0] = quadSize;
        vecIn[1] = 0;
        vecIn[2] = 0;
        ApplyMatrix(matrixPtr, vecIn, vecOut);
        *polyPtr = pos[0];
        M2C_FIELD(quadPtr, u16 *, -0x1A) = (u16) (pos[1] - 0xC8);
        M2C_FIELD(quadPtr, u16 *, -0x18) = pos[2];
        M2C_FIELD(quadPtr, u16 *, -0xC) = pos[0];
        M2C_FIELD(quadPtr, u16 *, -0xA) = pos[1];
        M2C_FIELD(quadPtr, u16 *, -8) = pos[2];
        M2C_FIELD(quadPtr, u16 *, 4) = pos[0];
        M2C_FIELD(quadPtr, u16 *, 6) = (u16) (pos[0] + 0xC8);
        M2C_FIELD(quadPtr, u16 *, 8) = pos[0];
        M2C_FIELD(quadPtr, s16 *, -0x14) = (s16) (*polyPtr + vecOut[0]);
        M2C_FIELD(quadPtr, u16 *, -0x12) = (u16) M2C_FIELD(quadPtr, u16 *, -0x1A);
        M2C_FIELD(quadPtr, s16 *, -0x10) = (s16) (M2C_FIELD(quadPtr, u16 *, -0x18) + vecOut[2]);
        M2C_FIELD(quadPtr, u16 *, -4) = (u16) (M2C_FIELD(quadPtr, u16 *, -0xC) + vecOut[0]);
        M2C_FIELD(quadPtr, u16 *, -2) = (u16) M2C_FIELD(quadPtr, u16 *, -0xA);
        M2C_FIELD(quadPtr, u16 *, 0) = M2C_FIELD(quadPtr, u16 *, -8) + vecOut[2];
        M2C_FIELD(quadPtr, s16 *, 0xC) = (s16) (M2C_FIELD(quadPtr, u16 *, 4) + vecOut[0]);
        M2C_FIELD(quadPtr, s16 *, 0xE) = (s16) (M2C_FIELD(quadPtr, u16 *, 6) + 0xC8);
        M2C_FIELD(quadPtr, s16 *, 0x10) = (s16) (M2C_FIELD(quadPtr, u16 *, 8) + vecOut[2]);
        pos[0] = M2C_FIELD(quadPtr, u16 *, -4);
        polyPtr += 148;
        pos[1] = M2C_FIELD(quadPtr, u16 *, -2);
        randOfs = M2C_FIELD(quadPtr, u16 *, 0);
        quadPtr += 148;
        pos[2] = randOfs;
    }
if (rowsLeft != 0) goto __repair_rows_;
}
