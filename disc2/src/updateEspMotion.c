/* identical to updateEspMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 spawnEsp(s32 arg0, s16 arg1, void *arg2, void *arg3);
void updateEspWorldPosition(void);
s32 CheckEnemyWeaponHit(s32 *arg0, s16 arg1, s32 *arg2, s32 arg3);
s32 scaCheckCollision(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 getGroundHeight(s16 arg0, s16 arg1);
extern s32 D_80010900[];
extern void *gIdentityMatrix;
extern s32 gEspHitPosX;
extern s32 gEspHitPosY;
extern s32 gEspHitPosZ;
extern s32 gScaCollisionFlg;
extern void *gEspWork;
extern s32 gEspRoutineTable[];

struct AW0F { s16 w[4]; };

/**
 * Advances one ESP object for a frame: snaps it to the floor when it is above the ground, otherwise
 * dampens its velocity and checks weapon hits, dispatching the object's animation/state callback
 * through its vtable.
 */
void updateEspMotion(void) {
    s32 pos[3];
    struct AW0F attackBox;
    s32 groundHeight;
    s32 hitCount;

    attackBox = *(struct AW0F *)D_80010900;
    groundHeight = getGroundHeight(M2C_FIELD(gEspWork, s16 *, 0x34), M2C_FIELD(gEspWork, s16 *, 0x38));
    if ((groundHeight != 0) && (groundHeight < M2C_FIELD(gEspWork, s16 *, 0x36))) {
        M2C_FIELD(gEspWork, s16 *, 0x36) = M2C_FIELD(gEspWork, s16 *, 0x36) + 0x1F4;
        spawnEsp(0x1A051C00, M2C_FIELD(gEspWork, s16 *, 0x22), &gIdentityMatrix, (s8 *)gEspWork + 0x34);
        ((void (*)(void))gEspRoutineTable[M2C_FIELD(gEspWork, u8 *, 2) + M2C_FIELD(gEspWork, s8 *, 0x1B)])();
        return;
    }
    M2C_FIELD(gEspWork, u8 *, 0xB) = M2C_FIELD(gEspWork, u8 *, 0xB) - 1;
    pos[0] = M2C_FIELD(gEspWork, s16 *, 0x34);
    pos[1] = M2C_FIELD(gEspWork, s16 *, 0x36);
    pos[2] = M2C_FIELD(gEspWork, s16 *, 0x38);
    groundHeight = scaCheckCollision(pos, 2, 0x2000, 0);
    M2C_FIELD(gEspWork, s32 *, 0x14) = groundHeight - 0xA;
    pos[1] += 0x3E8;
    hitCount = CheckEnemyWeaponHit(pos, M2C_FIELD(gEspWork, s16 *, 0x22), (s32 *)attackBox.w, M2C_FIELD(gEspWork, s8 *, 0x1B) + 0x30009);
    pos[1] -= 0x7D0;
    hitCount += CheckEnemyWeaponHit(pos, M2C_FIELD(gEspWork, s16 *, 0x22), (s32 *)attackBox.w, M2C_FIELD(gEspWork, s8 *, 0x1B) + 0x30009);
    if ((hitCount != 0) || (M2C_FIELD(gEspWork, u8 *, 0xB) == 0)) {
        M2C_FIELD(gEspWork, u16 *, 0x18) |= 0x80;
        gEspHitPosX = M2C_FIELD(gEspWork, s16 *, 0x34);
        gEspHitPosY = M2C_FIELD(gEspWork, s16 *, 0x36);
        gEspHitPosZ = M2C_FIELD(gEspWork, s16 *, 0x38);
        ((void (*)(void))gEspRoutineTable[M2C_FIELD(gEspWork, u8 *, 2) + M2C_FIELD(gEspWork, s8 *, 0x1B)])();
        return;
    }
    if (gScaCollisionFlg == 0) {
        return;
    }
    M2C_FIELD(gEspWork, s16 *, 0xC) = M2C_FIELD(gEspWork, s16 *, 0xC) - M2C_FIELD(gEspWork, s8 *, 8);
    M2C_FIELD(gEspWork, s16 *, 0xE) = M2C_FIELD(gEspWork, s16 *, 0xE) - M2C_FIELD(gEspWork, s8 *, 9);
    M2C_FIELD(gEspWork, s16 *, 0x10) = M2C_FIELD(gEspWork, s16 *, 0x10) - M2C_FIELD(gEspWork, s8 *, 0xA);
    M2C_FIELD(gEspWork, s16 *, 0x24) = M2C_FIELD(gEspWork, s16 *, 0x24) - M2C_FIELD(gEspWork, s16 *, 0xC);
    M2C_FIELD(gEspWork, s16 *, 0x26) = M2C_FIELD(gEspWork, s16 *, 0x26) - M2C_FIELD(gEspWork, s16 *, 0xE);
    M2C_FIELD(gEspWork, s16 *, 0x28) = M2C_FIELD(gEspWork, s16 *, 0x28) - M2C_FIELD(gEspWork, s16 *, 0x10);
    M2C_FIELD(gEspWork, s16 *, 0xC) = M2C_FIELD(gEspWork, s16 *, 0xC) - M2C_FIELD(gEspWork, s8 *, 8);
    M2C_FIELD(gEspWork, s16 *, 0xE) = M2C_FIELD(gEspWork, s16 *, 0xE) - M2C_FIELD(gEspWork, s8 *, 9);
    M2C_FIELD(gEspWork, s16 *, 0x10) = M2C_FIELD(gEspWork, s16 *, 0x10) - M2C_FIELD(gEspWork, s8 *, 0xA);
    M2C_FIELD(gEspWork, s16 *, 0x24) = M2C_FIELD(gEspWork, s16 *, 0x24) - (M2C_FIELD(gEspWork, s16 *, 0xC) / 3);
    M2C_FIELD(gEspWork, s16 *, 0x26) = M2C_FIELD(gEspWork, s16 *, 0x26) - (M2C_FIELD(gEspWork, s16 *, 0xE) / 3);
    M2C_FIELD(gEspWork, s16 *, 0x28) = M2C_FIELD(gEspWork, s16 *, 0x28) - (M2C_FIELD(gEspWork, s16 *, 0x10) / 3);
    updateEspWorldPosition();
    ((void (*)(void))gEspRoutineTable[M2C_FIELD(gEspWork, u8 *, 3) + M2C_FIELD(gEspWork, s8 *, 0x1B)])();
}
