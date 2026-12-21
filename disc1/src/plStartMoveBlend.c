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

M2C_UNK padVibInit();                            /* extern */
M2C_UNK stageSoundEffect(M2C_UNK, void *, void *);     /* extern */
extern s32 gGameStatusFlags;

/* Player work fields touched here: the motion sub-routine byte at 6, the world
 * position at 0x38 and the move/frame/blend bytes at 0x14C. */
typedef struct PlRoutineWork {
    /* 0x00 */ u8 pad00[6];
    /* 0x06 */ u8 routine;  /* Routine_2: motion sub-routine state */
    /* 0x07 */ u8 pad07[0x31];
    /* 0x38 */ s32 posX;    /* world position, also the 3D SE position */
    /* 0x3C */ s32 posY;
    /* 0x40 */ s32 posZ;
    /* 0x44 */ u8 pad44[0x108];
    /* 0x14C */ u8 moveNo;  /* motion number, indexes the motion's Seq table */
    /* 0x14D */ u8 moveCnt; /* frame within the motion */
    /* 0x14E */ u8 hokan;   /* blend frames for the motion change */
} PlRoutineWork;

/**
 * Player routine-table handler. When Routine_2 is 5 and either the 0x10 input
 * bit is clear or the status flag 0x2000 is clear, it moves the routine on to 6,
 * starts motion 7 at frame 0 with a 7-frame blend, plays 3D room SE 0 at the
 * player's position and resets the pad vibration queue.
 */
void plStartMoveBlend(PlRoutineWork *pEm, s32 padInput) {
    if ((!(padInput & 0x10) || !(gGameStatusFlags & 0x2000)) && pEm->routine == 5) {
        pEm->routine = 6;
        pEm->moveNo = 7;
        pEm->moveCnt = 0;
        pEm->hokan = 7;
        stageSoundEffect(0x02000001, &pEm->posX, pEm);
        padVibInit();
    }
}
