/* identical to espShotCollisionUpdate in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */

s32 randByte();
s32 spawnEsp();
s32 CheckEnemyWeaponHit();
s32 scaCheckCollision();
s32 getGroundHeight();
extern u8 D_80010964[];
extern char gIdentityMatrix[];
extern s32 gEspHitPosX;
extern s32 gEspHitPosY;
extern s32 gEspHitPosZ;
extern s32 gScaCollisionFlg;
extern void *gEspWork;
typedef struct {
    u8 fill0[8];
    s8 Add_x;
    s8 Add_y;
    u8 fill1[2];
    s16 Speed_x;
    s16 Speed_y;
    u8 fill2[0x10];
    u8 Anm_time;
    u8 Anm_cnt;
    u8 fill3[0x4E];
    s32 *pAnmseq;
} EW46;

/**
 * Advances an ESP shot effect. While the shot is flying it tests the floor, enemy weapon hits and
 * scenery collision, records the hit position and switches the effect into its impact/despawn state;
 * once hit it spawns the impact effect.
 */
void espShotCollisionUpdate(void) {
    s32 hit_kind;
    s32 pos[3];
    s32 at_work[2];
    s16 pos_x;
    s32 ground_y;
    

    { typedef struct { s32 a; s32 b; } __attribute__((packed)) P8; *(P8 *)&at_work[0] = *(P8 *)&D_80010964; }
    M2C_FIELD(gEspWork, u8 *, 2) -= 1;
    if (M2C_FIELD(gEspWork, u8 *, 2) == 0) {
        M2C_FIELD(gEspWork, s8 *, 9) = -0xA;
    }
    if (M2C_FIELD(gEspWork, u8 *, 3) != 0) {
        if (M2C_FIELD(gEspWork, u8 *, 2) == 3) {
            spawnEsp(0x040C2000, 0, gIdentityMatrix, gEspWork + 0x34);
            if (hit_kind == 2) {
                spawnEsp((((randByte() % 5) * 0x64) + 0x2100) | 0x05060000, 0, gIdentityMatrix, gEspWork + 0x34);
            }
        }
    } else {
        pos[0] = (s32) M2C_FIELD(gEspWork, s16 *, 0x34);
        pos[1] = (s32) M2C_FIELD(gEspWork, s16 *, 0x36);
        pos[2] = (s32) M2C_FIELD(gEspWork, s16 *, 0x38);
        pos_x = M2C_FIELD(gEspWork, s16 *, 0x34);
        hit_kind = 0;
        ground_y = getGroundHeight(pos_x, pos_x);
        if (ground_y != 0) {
            if (ground_y < M2C_FIELD(gEspWork, s16 *, 0x36)) {
                M2C_FIELD(gEspWork, u16 *, 0x3A) = (u16) ((M2C_FIELD(gEspWork, u16 *, 0x3A) * 0x41) / 100);
                spawnEsp(0x030F2000, 0, gIdentityMatrix, gEspWork + 0x34);
                hit_kind = 3;
            }
        }
        if (CheckEnemyWeaponHit(pos, M2C_FIELD(gEspWork, s16 *, 0x22), at_work, 0x20010) != 0) {
            gEspHitPosX = (s32) M2C_FIELD(gEspWork, s16 *, 0x34);
            gEspHitPosY = (s32) M2C_FIELD(gEspWork, s16 *, 0x36);
            hit_kind = 2;
            gEspHitPosZ = (s32) M2C_FIELD(gEspWork, s16 *, 0x38);
        }
        if (scaCheckCollision(pos, 2, 0x2000, 0) < pos[1]) {
            hit_kind = 1;
        }
        if (gScaCollisionFlg != 0) {
            hit_kind = 1;
            M2C_FIELD(gEspWork, u16 *, 0x3A) = (u16) ((M2C_FIELD(gEspWork, u16 *, 0x3A) * 0x46) / 100);
        }
        if (hit_kind != 0) {
            EW46 *pEsp;
            EW46 *pE2;
            pEsp = (EW46 *)gEspWork;
            pEsp->Add_x = 0;
            pEsp->Speed_x = 0;
            pE2 = (EW46 *)gEspWork;
            pE2->Add_y = 0;
            M2C_FIELD(gEspWork, u8 *, 0x21) = 0xCU;
            M2C_FIELD(gEspWork, u8 *, 0x20) = (u8) M2C_FIELD((M2C_FIELD(gEspWork, s32 *, 0x70) + (M2C_FIELD(gEspWork, u8 *, 0x21) << 3)), u8 *, 2);
            M2C_FIELD(gEspWork, s16 *, 0xE) = 0x14;
            M2C_FIELD(gEspWork, u8 *, 2) = 6U;
            M2C_FIELD(gEspWork, u8 *, 3) = 1U;
        }
    }
}
