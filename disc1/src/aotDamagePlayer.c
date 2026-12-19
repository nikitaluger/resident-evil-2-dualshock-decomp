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

M2C_UNK moveByFacingXZ(void *, s32);
s32 getDirectionAngle(s32, s32, s32, s32);
M2C_UNK padVibSet0(M2C_UNK, M2C_UNK);
M2C_UNK padVibSet1(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct { void *value; } D_800CE330;
extern void *D_800EAD94;

/**
 * AOT handler that damages the current entity: applies the AOT data's damage to Life and either sets
 * the death routine or the damage routine plus a knockback away from the AOT center, shaking the
 * controller. Returns 1.
 */
s32 aotDamagePlayer(void *aotData) {
    s32 pushAngle;
    u16 statusFlg;
    u8 damageFlg;
    void *pAotData;

    damageFlg = M2C_FIELD(D_800CE330.value, u8 *, 0x1D3);
    if (!(damageFlg & 0x80)) {
        pAotData = aotData;
        statusFlg = M2C_FIELD(D_800CE330.value, u16 *, 0x154);
        if (statusFlg & 2) {
            M2C_FIELD(D_800CE330.value, u16 *, 0x154) = (u16) (statusFlg & 0xFFFD);
        } else {
            M2C_FIELD(D_800CE330.value, u8 *, 0x1D3) = (u8) (damageFlg | 0x80);
            M2C_FIELD(D_800CE330.value, u16 *, 0x156) = (u16) (M2C_FIELD(D_800CE330.value, u16 *, 0x156) - M2C_FIELD(pAotData, u16 *, 2));
            if ((s16) M2C_FIELD(D_800CE330.value, u16 *, 0x156) < 0) {
                if (M2C_FIELD(D_800CE330.value, u8 *, 4) != 3) {
                    M2C_FIELD(D_800CE330.value, u8 *, 4) = 3U;
                    M2C_FIELD(D_800CE330.value, s8 *, 5) = 0;
                    M2C_FIELD(D_800CE330.value, s8 *, 6) = 0;
                    M2C_FIELD(D_800CE330.value, s8 *, 7) = 0;
                }
            } else {
                M2C_FIELD(D_800CE330.value, u8 *, 4) = 2U;
                M2C_FIELD(D_800CE330.value, s8 *, 5) = (s8) M2C_FIELD(pAotData, u16 *, 0);
                M2C_FIELD(D_800CE330.value, s8 *, 6) = 0;
                M2C_FIELD(D_800CE330.value, s8 *, 7) = 0;
                pushAngle = getDirectionAngle(M2C_FIELD(D_800EAD94, s16 *, 4) + ((u16) M2C_FIELD(D_800EAD94, u16 *, 8) >> 1), M2C_FIELD(D_800EAD94, s16 *, 6) + ((u16) M2C_FIELD(D_800EAD94, u16 *, 0xA) >> 1), M2C_FIELD(D_800CE330.value, s32 *, 0x38), M2C_FIELD(D_800CE330.value, s32 *, 0x40)) - M2C_FIELD(D_800CE330.value, s16 *, 0x76);
                M2C_FIELD(D_800CE330.value, s16 *, 0x144) = 0xC8;
                moveByFacingXZ(D_800CE330.value, pushAngle);
                padVibSet0(4, 0);
                padVibSet1(0xA, 0x96, 0);
            }
        }
    }
    return 1;
}
