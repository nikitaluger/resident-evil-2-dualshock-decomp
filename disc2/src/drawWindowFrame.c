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

extern u8 gDrawBufferId[];
extern s32 *gMessageWork;
void func_8008FB00(void *);
void addPrimitive(void *, void *);

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} LINE_F2;

typedef struct {
    u8 pad0[0x5360];
    LINE_F2 Line_work[2][4];
} COM_WORK;

/**
 * Draws a window frame into the message work area: fills the four line
 * primitives of the current draw buffer, sets their corner coordinates, and
 * adds them to the ordering table.
 */
void drawWindowFrame(s16 x0, s16 y0, s16 x1, s16 y1) {
    COM_WORK *pCom;
    u32 Buf;
    s32 i;
    LINE_F2 *pLine;

    pCom = (COM_WORK *) gMessageWork;
    Buf = gDrawBufferId[0];
    pLine = pCom->Line_work[Buf];
    for (i = 0; i < 4; i++) {
        *(u32 *) &pLine[i].r0 = 0x00FFFFFF;
    }
    pLine[0].x0 = x0;
    pLine[0].x1 = x1;
    pLine[1].x0 = x0;
    pLine[1].x1 = x1;
    pLine[2].x0 = x0;
    pLine[2].x1 = x0;
    pLine[3].x0 = x1;
    pLine[3].x1 = x1;
    pLine[0].y0 = y0;
    pLine[0].y1 = y0;
    pLine[1].y0 = y1;
    pLine[1].y1 = y1;
    pLine[2].y0 = y0;
    pLine[2].y1 = y1;
    pLine[3].y0 = y0;
    pLine[3].y1 = y1;
    for (i = 3; i >= 0; i--) {
        func_8008FB00(&pCom->Line_work[gDrawBufferId[0]][i]);
        addPrimitive((void *) ((u8 *) gDrawBufferId - 0x23B4 + (gDrawBufferId[0] << 12)), &pCom->Line_work[gDrawBufferId[0]][i]);
    }
}
