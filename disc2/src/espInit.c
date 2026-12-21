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
    unsigned char Routine0;      /* 0x00: current ESP routine/state */
    unsigned char Routine1;      /* 0x01: next ESP routine/state */
    unsigned char field2;        /* 0x02: flag */
    unsigned char pad3[5];       /* 0x03 */
    signed char field8;          /* 0x08: timer offset (negative random) */
    unsigned char field9;        /* 0x09: flag */
    unsigned char padA[2];       /* 0x0A */
    short fieldC;                /* 0x0C: timer duration */
    short fieldE;                /* 0x0E: timer counter */
    unsigned char pad10[2];      /* 0x10 */
    unsigned short field12;      /* 0x12: flags */
    unsigned char pad14[4];      /* 0x14 */
    unsigned short Be_flg;       /* 0x18: big-endian flag */
    unsigned char pad1A[8];      /* 0x1A */
    short DirY;                  /* 0x22: facing angle Y */
    unsigned char pad24[0x10];   /* 0x24 */
    short Pos_x;                 /* 0x34: position X */
    short Pos_y;                 /* 0x36: position Y */
    short Pos_z;                 /* 0x38: position Z */
    unsigned short Mag;          /* 0x3A: detection magnitude */
    unsigned char pad3C[6];      /* 0x3C */
    short field42;               /* 0x42: random duration */
} ESP_WORK;

extern ESP_WORK *gEspWork;

int randByte(void);

/**
 * Initializes ESP (enemy sensing) work: clears routine/flag fields,
 * sets routine states 0x13/0x1D, picks a random timer offset (-10..-20)
 * and a random duration (0x26..0x2D), and clears flag bit 0.
 */
void espInit(void) {
    ESP_WORK *wk;
    int temp_ret;
    int temp_v0;

    wk = gEspWork;
    wk->field9 = 0;
    wk->field2 = 0;
    wk->fieldE = 0;
    gEspWork->Routine0 = 0x13;
    gEspWork->Routine1 = 0x1D;
    gEspWork->fieldC = 0xB4;
    temp_ret = randByte();
    gEspWork->field8 = -0xA - (temp_ret % 11);
    temp_v0 = randByte();
    gEspWork->field42 = (temp_v0 % 8) + 0x26;
    gEspWork->field12 &= 0xFFFE;
}
