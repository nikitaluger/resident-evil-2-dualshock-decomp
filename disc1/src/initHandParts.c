/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

/* One entry of a model's PARTS_W array (0xAC bytes each); only the fields this
 * function touches are named. */
typedef struct {
    /* 0x00 */ s32 Be_flg;
    /* 0x04 */ u8 pad04[0x28];
    /* 0x2C */ s32 Pos_x;
    /* 0x30 */ s32 Pos_y;
    /* 0x34 */ s32 Pos_z;
    /* 0x38 */ u8 pad38[0x32];
    /* 0x6A */ s16 Cdir_y;
    /* 0x6C */ u8 pad6C[0x2C];
    /* 0x98 */ s16 Free[2];
    /* 0x9C */ u8 pad9C[0x10];
} PartsW;

/* Work struct shared by players, enemies and weapon models (ENEMY_WORK);
 * only the parts array pointer is needed here. */
typedef struct {
    /* 0x000 */ u8 pad00[0x198];
    /* 0x198 */ PartsW *pSin_parts_ptr;
} EnemyWork;

/* Be_flg bits: the part is drawn, and its work area is kept. */
#define PARTS_BE_PRESENT 1
#define PARTS_BE_KEEP_WORKM 0x40

/**
 * initHandParts - initialize the hand-attached parts of a model.
 *
 * Slots 15-18 of the model's PARTS_W array get their hand offsets, a zero
 * angle and zero free work, and are marked present with their work area kept
 * (the same setup plWeaponPartsInit does for the odd weapon ids).
 */
void initHandParts(void *arg0) {
    PartsW *parts;

    parts = ((EnemyWork *) arg0)->pSin_parts_ptr;
    parts[15].Pos_x = -0x28;
    parts[15].Pos_y = -0x170;
    parts[16].Pos_x = -0x30;
    parts[16].Pos_y = -0x20;
    parts[17].Pos_x = -0x5B;
    parts[17].Pos_y = 0x61;
    parts[18].Pos_x = -1;
    parts[18].Pos_y = 0x7F;
    parts[15].Pos_z = 0;
    parts[15].Free[0] = 0;
    parts[15].Free[1] = 0;
    parts[15].Cdir_y = 0;
    parts[16].Pos_z = 0;
    parts[16].Free[0] = 0;
    parts[16].Free[1] = 0;
    parts[16].Cdir_y = 0;
    parts[17].Pos_z = 0;
    parts[17].Free[0] = 0;
    parts[17].Free[1] = 0;
    parts[17].Cdir_y = 0;
    parts[18].Pos_z = 0;
    parts[18].Free[0] = 0;
    parts[18].Free[1] = 0;
    parts[18].Cdir_y = 0;
    parts[15].Be_flg |= PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM;
    parts[16].Be_flg |= PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM;
    parts[17].Be_flg |= PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM;
    parts[18].Be_flg |= PARTS_BE_PRESENT | PARTS_BE_KEEP_WORKM;
}
