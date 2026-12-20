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

/* Fields of the current ESP descriptor touched here; the rest is opaque. */
typedef struct {
    u8 pad00[2];
    u8 routine;       /* 0x02: index into gEspRoutines */
    u8 pad03[1];
    u16 sizeX;        /* 0x04: horizontal size, grows while away from the player */
    u16 posY;         /* 0x06: vertical offset, sinks while away from the player */
    u8 pad08[0x13];
    u8 expandFrames;  /* 0x1B: frames spent expanding (stops at 0x14) */
    u8 pad1C[0x1A];
    s16 screenY;      /* 0x36: effect Y used for the range test */
} EspCurrent;

extern void (*gEspRoutines[])(void *);
extern s32 Player_Pos_y;
extern s16 D_800CFC90;
extern EspCurrent *gEspCurrent;

/**
 * Updates the current ESP effect: when it is in range of the player it delegates
 * to its per-type routine; otherwise it keeps expanding and sinking it for a
 * while, so an off-screen effect fades naturally.
 */
void espUpdateCurrent(void *arg0) {
    u16 scale;
    u16 y;
    s32 yTmp;

    if ((Player_Pos_y + D_800CFC90) - 1000 < gEspCurrent->screenY) {
        gEspRoutines[gEspCurrent->routine](arg0);
    } else {
        if ((s8)gEspCurrent->expandFrames < 0x14) {
            scale = gEspCurrent->sizeX;
            gEspCurrent->sizeX = scale + (s32)scale * 0x26 / 1000;
            gEspCurrent->expandFrames = gEspCurrent->expandFrames + 1;
        } else {
            gEspCurrent->sizeX = gEspCurrent->sizeX;
        }
        y = gEspCurrent->posY;
        yTmp = y;
        gEspCurrent->posY = y + yTmp / 200;
    }
}
