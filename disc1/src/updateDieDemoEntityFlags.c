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

s32 SquareRoot0();
extern s32 ppEnemyEnd;
extern s32 gSystemFlg[];
extern s32 gPlayerWork;
extern s32 Player_Pos_x;
extern s32 Player_Pos_z;
extern void *pPlayerEnemy;
extern void *gEnemy1Ptr;
extern s32 dieDemo;

/**
 * Updates entity visibility flags during the death/demo camera sequence. Iterates active entities and
 * sets hidden/near-camera bits based on system mode, spy-camera state, and distance to the player or
 * spy target.
 */
void updateDieDemoEntityFlags(void) {
    register s8 *entity;
    register s8 **entityPtr;
    s32 *entityListEnd;
    s32 flagMask;

    if ((gSystemFlg[0] & 4) != 0) {
        entityPtr = (s8 **)((s8 *)&gSystemFlg[0] + 0x2A4);
        if ((s8 *)ppEnemyEnd != (s8 *)entityPtr) {
            flagMask = 0x80000;
            entityListEnd = (s32 *)((s8 *)gSystemFlg - 0x1840);
            do {
                entity = *entityPtr;
                if ((M2C_FIELD(entity, s32 *, 0) & 1) != 0) {
                    M2C_FIELD(entity, s32 *, 0) |= flagMask;
                }
                entityPtr++;
            } while (entityPtr != (s8 **)*entityListEnd);
        }
        (*(s32 *)((s8 *)Room_player_flg + 0x2)) |= 0x80000;
        return;
    }
    entityPtr = (s8 **)((s8 *)&gSystemFlg[0] + 0x2A4);
    if ((s8 *)ppEnemyEnd != (s8 *)entityPtr) {
        do {
            entity = *entityPtr;
            if ((M2C_FIELD(entity, s32 *, 0) & 1) != 0) {
                if ((M2C_FIELD(entity, u16 *, 0x10E) & 0xC400) != 0) {
                    M2C_FIELD(entity, s32 *, 0) |= 0x80000;
                } else if ((M2C_FIELD(&dieDemo, u8 *, 0x1E8) & 1) == 0) {
                    if (SquareRoot0((Player_Pos_x - M2C_FIELD(entity, s32 *, 0x38)) * (Player_Pos_x - M2C_FIELD(entity, s32 *, 0x38)) + (Player_Pos_z - M2C_FIELD(entity, s32 *, 0x40)) * (Player_Pos_z - M2C_FIELD(entity, s32 *, 0x40))) < 0x1C21) {
                        goto near_set;
                    }
                    if (M2C_FIELD(entity, u8 *, 8) != 41) {
                        M2C_FIELD(entity, s32 *, 0) |= 0x80000;
                    }
                } else {
                    if (SquareRoot0((M2C_FIELD(gEnemy1Ptr, s32 *, 0x38) - M2C_FIELD(entity, s32 *, 0x38)) * (M2C_FIELD(gEnemy1Ptr, s32 *, 0x38) - M2C_FIELD(entity, s32 *, 0x38)) + (M2C_FIELD(gEnemy1Ptr, s32 *, 0x40) - M2C_FIELD(entity, s32 *, 0x40)) * (M2C_FIELD(gEnemy1Ptr, s32 *, 0x40) - M2C_FIELD(entity, s32 *, 0x40))) >= 0x1C21) {
                        if (M2C_FIELD(entity, u8 *, 8) != 41) {
                            M2C_FIELD(entity, s32 *, 0) |= 0x80000;
                        }
                    } else {
near_set:
                        M2C_FIELD(entity, s32 *, 0) |= 8;
                    }
                }
            }
            entityPtr++;
        } while (entityPtr != (s8 **)ppEnemyEnd);
    }
    if ((M2C_FIELD(&dieDemo, u8 *, 0x1E8) & 1) == 0) {
        *(s32 *)pPlayerEnemy &= 0xFFF7FFFF;
        *(s32 *)pPlayerEnemy |= 8;
        return;
    }
    *M2C_FIELD(gEnemy1Ptr, s32 **, 0x1B4) &= 0xFFF7FFFF;
    *M2C_FIELD(gEnemy1Ptr, s32 **, 0x1B4) |= 8;
    (*(s32 *)((s8 *)Room_player_flg + 0x2)) |= 0x80000;
    M2C_FIELD(gEnemy1Ptr, s32 *, 0) &= 0xFFF7FFFF;
}
