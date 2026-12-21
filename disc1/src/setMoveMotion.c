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

typedef struct MotionSeqWork {
    u8 pad00[0x14C];
    u8 moveNo;    /* move number, indexes the motion's Seq table */
    u8 moveCnt;   /* frame within the move */
    u8 moveParam; /* move parameter (speed/blend) */
} MotionSeqWork;

s32 updateMotionSequence();

/**
 * Sets up a joint-animated actor move (move number, frame counter, parameter),
 * then advances the motion sequence by one frame. Returns 1 when the move
 * has played all its frames.
 */
s32 setMoveMotion(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    MotionSeqWork *pWork;

    pWork = (MotionSeqWork *)arg0;
    if (pWork->moveNo != arg1) {
        pWork->moveNo = (u8)arg1;
        pWork->moveCnt = 0;
        pWork->moveParam = (u8)arg2;
    }
    return updateMotionSequence(arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C), (0x1000U / (u32)(arg2 + 1)) | (arg3 << 0x10)) != 0;
}
