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

/* Object model work: world-space hit ("at") box setup for an object model.
 * dirY bit 0x400 swaps the X/Z offsets (mirrored orientation). */
typedef struct ObjModelWork {
    unsigned char pad0[0x38];
    int posX;          /* 0x38: world position X */
    int posY;          /* 0x3C: world position Y */
    int posZ;          /* 0x40: world position Z */
    unsigned char pad2[0x32];
    unsigned short dirY;   /* 0x74: direction Y; bit 0x400 swaps X/Z offsets */
    unsigned char pad3[0xC];
    int atX;           /* 0x84: at-box world X */
    int atY;           /* 0x88: at-box world Y */
    int atZ;           /* 0x8C: at-box world Z */
    unsigned short atW;    /* 0x90: at-box width */
    unsigned short atD;    /* 0x92: at-box depth */
    unsigned short ofsX;   /* 0x94: local offset X */
    unsigned short ofsZ;   /* 0x96: local offset Z */
    short ofsY;        /* 0x98: local offset Y */
    unsigned short srcW;   /* 0x9A: source width */
    unsigned short srcD;   /* 0x9C: source depth */
    short pad4;        /* 0x9E */
    short atwX;        /* 0xA0: world offset X (after swap) */
    short atwZ;        /* 0xA2: world offset Z (after swap) */
} ObjModelWork;

/* Computes the world-space position of an object's hit ("at") box: applies the
 * local offset (swapping X/Z when dirY bit 0x400 is set) and adds it to the
 * object position; also stores the at-box width/depth. */
void omaSetAt(ObjModelWork *pOm) {
    if ((pOm->dirY & 0x400) != 0) {
        pOm->atwX = pOm->ofsZ;
        pOm->atwZ = pOm->ofsX;
        pOm->atW = pOm->srcD;
        pOm->atD = pOm->srcW;
    } else {
        pOm->atwX = pOm->ofsX;
        pOm->atwZ = pOm->ofsZ;
        pOm->atW = pOm->srcW;
        pOm->atD = pOm->srcD;
    }
    pOm->atX = pOm->posX + pOm->atwX;
    pOm->atY = pOm->posY + pOm->ofsY;
    pOm->atZ = pOm->posZ + pOm->atwZ;
}
