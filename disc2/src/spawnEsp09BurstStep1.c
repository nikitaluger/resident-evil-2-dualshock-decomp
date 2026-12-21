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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Free0;
    u8 Free1;
    u16 Transx;
    u16 Transy;
    s8 Add_x;
    s8 Add_y;
    s8 Add_z;
    u8 Free2;
    s16 Speed_x;
    s16 Speed_y;
    s16 Speed_z;
    u16 Free3;
    u16 Free4;
    u16 Free5;
    u16 Be_flg;
    u8 Wk_no;
    s8 Padd0;
    u8 Id;
    u8 Id2;
    u8 Type;
    u8 Mov_cnt;
    u8 Anm_time;
    u8 Anm_cnt;
    s16 DirY;
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u16 Tpage;
    s16 Hot_x;
    s16 Hot_y;
    s16 Hot_z;
    u16 Clut;
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u16 Mag;
    s16 Old_x;
    s16 Old_y;
    s16 Old_z;
    s16 Padd1;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    s16 Padd2;
    s16 m[3][3];
    s16 Padd3;
    s32 t[3];
    MATRIX *pMat;
    void *pAnmseq;
    void *pSprg;
    void *pMoveseq;
} ESP_WORK;

s32 randByte(void);
s32 spawnEsp(u32 bit, s16 dir_y, MATRIX *pmat, void *svec);
extern ESP_WORK *gEspWork;

/**
 * Spawns the first three ESP effect 0x09 sub-sprites (types Free0..Free0+2) at the current ESP
 * work position with a random direction, then advances Routine0 to the second burst step.
 */
void spawnEsp09BurstStep1(void) {
    spawnEsp((gEspWork->Free0 << 0x10) | 0x09000800, (s16) (randByte() * 0x10), gEspWork->pMat, &gEspWork->Hot_x);
    spawnEsp(((gEspWork->Free0 + 1) << 0x10) | 0x09001000, (s16) (randByte() * 0x10), gEspWork->pMat, &gEspWork->Hot_x);
    spawnEsp(((gEspWork->Free0 + 2) << 0x10) | 0x09000C00, (s16) (randByte() * 0x10), gEspWork->pMat, &gEspWork->Hot_x);
    gEspWork->Routine0 = 0x2A;
}
