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

typedef struct {
    int X;
    int Y;
    int Z;
    unsigned short W;
    unsigned short D;
    short Ofs_x;
    short Ofs_z;
    unsigned char pad14[6];
    unsigned short At_h;
} AT_DATA;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x84 - 4];
    AT_DATA Atd[1];
    unsigned char pad2[0x1F8 - 0x84 - 0x1C];
} OM_WORK;

typedef struct {
    OM_WORK Ob_model[32];
    OM_WORK *pObj_work_end;
} GLOBAL;

typedef struct {
    unsigned char pad[0x3C];
    int Pos_y;
    unsigned char pad2[0x1E4 - 0x40];
    void *pOn_om;
} ENEMY_WORK;

extern GLOBAL gObjectModelWork;

OM_WORK *findObjectUnderEnemy(ENEMY_WORK *pEm, AT_DATA *pEat) {
    OM_WORK *pOm2;
    int W;
    int D;
    int Flg;

    for (pOm2 = gObjectModelWork.Ob_model; pOm2 < gObjectModelWork.pObj_work_end; pOm2++) {
        if ((pOm2->Be_flg & 0x101) == 0x101) {
            if (((pOm2->Be_flg & 2) == 0) && (pEm->Pos_y == pOm2->Atd[0].Y - pOm2->Atd[0].At_h)) {
                D = -(int) (pEat->W >> 1);
                W = D + pOm2->Atd[0].W;
                D += pOm2->Atd[0].D;
                Flg = (unsigned int) ((pOm2->Atd[0].X - pEat->X) + W) > (unsigned int) (W * 2);
                if ((unsigned int) ((pOm2->Atd[0].Z - pEat->Z) + D) > (unsigned int) (D * 2)) {
                    Flg |= 2;
                }
                if (Flg == 0) {
                    return pOm2;
                }
            }
        }
    }
    return (OM_WORK *) pEm->pOn_om;
}
