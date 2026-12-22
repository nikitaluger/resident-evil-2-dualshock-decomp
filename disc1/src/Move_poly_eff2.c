#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 getTPage(s32, s32, s32, s32);
s32 getClut(s32, s32);
void setPrimSemiTrans(void *, s32);
s32 Rnd();
void ApplyMatrixSV(u16 *, u16 *, u16 *);
void RotMatrix(u8 *, u16 *);
extern u8 gPolyEff2Work[];
extern s8 D_800C434A;
extern s32 Player_Pos_x;
extern s32 Player_Pos_y;
extern s32 Player_Pos_z;
extern u16 gPlayerFacingY;
extern u16 gPolyEff2[];

/**
 * Initializes and updates 8 polygon effect entries for effect type 2: on first run it sets up quad
 * positions/colors, then each frame advances their positions with a rotated offset and small random
 * yaw variation.
 */
void Move_poly_eff2(void) {
    u16 vecIn[4];
    u16 vecOut[4];
    u16 pt[4];
    u16 mat[32];
    u16 *pMat;
    u8 *pPew;
    s32 var_s4;
    u16 *var_s0;
    u16 *var_s0_2;
    u16 *var_s3;
    s32 c20;
    s32 cA0;
    s32 c226;
    u16 temp_v0;

    var_s4 = 8;
    var_s3 = gPolyEff2;
    pPew = gPolyEff2Work;
    pPew[0] = 1;
    if (D_800C434A != 0) {
        if (D_800C434A == 1) {
            goto block_6;
        }
        return;
    }
    c20 = 0x20;
    cA0 = 0xA0;
    var_s0 = (u16 *) ((s8 *) var_s3 + 0x104);
    __repair_rows: {
        M2C_FIELD(var_s0, s8 *, 2) = 1;
        setPrimSemiTrans((s8 *) var_s3 + 0x30, 1);
        setPrimSemiTrans((s8 *) var_s3 + 0x64, 1);
        setPrimSemiTrans((s8 *) var_s3 + 0x98, 1);
        setPrimSemiTrans((s8 *) var_s3 + 0xCC, 1);
        M2C_FIELD(var_s0, s16 *, -0xBA) = getTPage(2, 0, 0x40, 0xF0);
        M2C_FIELD(var_s0, s16 *, -0xC6) = getClut(0, 0x1E2);
        M2C_FIELD(var_s0, s16 *, -0x86) = getTPage(2, 0, 0x40, 0);
        M2C_FIELD(var_s0, s16 *, -0x92) = getClut(0, 0x1E2);
        M2C_FIELD(var_s0, u8 *, -0xC8) = c20;
        M2C_FIELD(var_s0, u8 *, -0xC7) = c20;
        M2C_FIELD(var_s0, u8 *, -0xBC) = cA0;
        M2C_FIELD(var_s0, u8 *, -0xBB) = c20;
        M2C_FIELD(var_s0, u8 *, -0xB0) = c20;
        M2C_FIELD(var_s0, u8 *, -0xAF) = cA0;
        M2C_FIELD(var_s0, u8 *, -0xA4) = cA0;
        M2C_FIELD(var_s0, u8 *, -0xA3) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x94) = c20;
        M2C_FIELD(var_s0, u8 *, -0x93) = c20;
        M2C_FIELD(var_s0, u8 *, -0x88) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x87) = c20;
        M2C_FIELD(var_s0, u8 *, -0x7C) = c20;
        M2C_FIELD(var_s0, u8 *, -0x7B) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x70) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x6F) = cA0;
        M2C_FIELD(var_s0, s16 *, -0x52) = getTPage(2, 0, 0, 0xF0);
        M2C_FIELD(var_s0, s16 *, -0x5E) = getClut(0, 0x1E2);
        M2C_FIELD(var_s0, s16 *, -0x1E) = getTPage(2, 0, 0, 0);
        M2C_FIELD(var_s0, s16 *, -0x2A) = getClut(0, 0x1E2);
        M2C_FIELD(var_s0, u8 *, -0x60) = c20;
        M2C_FIELD(var_s0, u8 *, -0x5F) = c20;
        M2C_FIELD(var_s0, u8 *, -0x54) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x53) = c20;
        M2C_FIELD(var_s0, u8 *, -0x48) = c20;
        M2C_FIELD(var_s0, u8 *, -0x47) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x3C) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x3B) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x2C) = c20;
        M2C_FIELD(var_s0, u8 *, -0x2B) = c20;
        M2C_FIELD(var_s0, u8 *, -0x20) = cA0;
        M2C_FIELD(var_s0, u8 *, -0x1F) = c20;
        M2C_FIELD(var_s0, u8 *, -0x14) = c20;
        M2C_FIELD(var_s0, u8 *, -0x13) = cA0;
        M2C_FIELD(var_s0, u8 *, -8) = cA0;
        M2C_FIELD(var_s0, u8 *, -7) = cA0;
        M2C_FIELD(var_s0, s16 *, -4) = 0;
        M2C_FIELD(var_s0, s16 *, -2) = 0;
        M2C_FIELD(var_s0, u16 *, 0) = 0;
        var_s0 += 148;
        var_s3 += 148;
        var_s4 -= 1;
    }
if (var_s4 != 0) goto __repair_rows;
    pPew[2] = 1;
    var_s4 = 8;
block_6:
    c226 = 0x226;
    pt[0] = (u16) Player_Pos_x;
    pMat = mat;
    var_s0_2 = (u16 *) ((s8 *) var_s3 + 0x1C);
    pt[1] = Player_Pos_y - 0x7D0;
    pt[2] = (u16) Player_Pos_z;
    __repair_rows_: {
        var_s4 -= 1;
        temp_v0 = (Rnd() & 0x7F) - 0x40;
        M2C_FIELD(var_s0_2, s16 *, 0xE6) = (s16) (gPlayerFacingY + temp_v0);
        RotMatrix((u8 *) var_s3 + 0x100, pMat);
        vecIn[0] = c226;
        vecIn[1] = 0;
        vecIn[2] = 0;
        ApplyMatrixSV(pMat, vecIn, vecOut);
        *var_s3 = pt[0];
        M2C_FIELD(var_s0_2, u16 *, -0x1A) = (u16) (pt[1] - 0xC8);
        M2C_FIELD(var_s0_2, u16 *, -0x18) = pt[2];
        M2C_FIELD(var_s0_2, u16 *, -0xC) = pt[0];
        M2C_FIELD(var_s0_2, u16 *, -0xA) = pt[1];
        M2C_FIELD(var_s0_2, u16 *, -8) = pt[2];
        M2C_FIELD(var_s0_2, u16 *, 4) = pt[0];
        M2C_FIELD(var_s0_2, u16 *, 6) = (u16) (pt[0] + 0xC8);
        M2C_FIELD(var_s0_2, u16 *, 8) = pt[0];
        M2C_FIELD(var_s0_2, s16 *, -0x14) = (s16) (*var_s3 + vecOut[0]);
        M2C_FIELD(var_s0_2, u16 *, -0x12) = (u16) M2C_FIELD(var_s0_2, u16 *, -0x1A);
        M2C_FIELD(var_s0_2, s16 *, -0x10) = (s16) (M2C_FIELD(var_s0_2, u16 *, -0x18) + vecOut[2]);
        M2C_FIELD(var_s0_2, u16 *, -4) = (u16) (M2C_FIELD(var_s0_2, u16 *, -0xC) + vecOut[0]);
        M2C_FIELD(var_s0_2, u16 *, -2) = (u16) M2C_FIELD(var_s0_2, u16 *, -0xA);
        M2C_FIELD(var_s0_2, u16 *, 0) = M2C_FIELD(var_s0_2, u16 *, -8) + vecOut[2];
        M2C_FIELD(var_s0_2, s16 *, 0xC) = (s16) (M2C_FIELD(var_s0_2, u16 *, 4) + vecOut[0]);
        M2C_FIELD(var_s0_2, s16 *, 0xE) = (s16) (M2C_FIELD(var_s0_2, u16 *, 6) + 0xC8);
        M2C_FIELD(var_s0_2, s16 *, 0x10) = (s16) (M2C_FIELD(var_s0_2, u16 *, 8) + vecOut[2]);
        pt[0] = M2C_FIELD(var_s0_2, u16 *, -4);
        var_s3 += 148;
        pt[1] = M2C_FIELD(var_s0_2, u16 *, -2);
        temp_v0 = M2C_FIELD(var_s0_2, u16 *, 0);
        var_s0_2 += 148;
        pt[2] = temp_v0;
    }
if (var_s4 != 0) goto __repair_rows_;
}
