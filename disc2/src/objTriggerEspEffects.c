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

struct OBJ_MODEL_WORK {
    s32 Be_flg;
    u8 pad0[0x20];
    u8 M[0x121];
    u8 Free0;
    u8 pad1[0xB2];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
};
extern u8 *gRoomWork;
extern struct OBJ_MODEL_WORK gObjectModelWork[];
void espCall(s32 arg0, s32 arg1, u8 *arg2, s16 *arg3);

/**
 * Loops over active object model entries and triggers an ESP effect at each
 * one's matrix position with a downward offset.
 */
void objTriggerEspEffects(void) {
    u32 Cnt;
    u32 i;
    u32 D0;
    struct SVECTOR Svec;
    struct OBJ_MODEL_WORK *pOm;

    Cnt = gRoomWork[2];
    for (i = 0; i < Cnt;) {
        pOm = &gObjectModelWork[i++];
        if ((pOm->Be_flg & 1) == 0) {
            continue;
        }
        D0 = pOm->Free0;
        if ((pOm->Free0 & 0x80) == 0) {
            continue;
        }
        D0 = (D0 & 0x60) >> 5;
        Svec.vx = 0;
        Svec.vy = -90;
        Svec.vz = 0;
        if (D0 == 0) {
            D0 = 1;
        }
        espCall(((D0 * 8) + 7) << 0x10 | 0x05002800, 0, pOm->M, (s16 *)&Svec);
    }
}
