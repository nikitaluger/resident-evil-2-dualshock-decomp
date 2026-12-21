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

s32 stepMessageFrameAnim(u32 X, u32 Y, u32 W, u32 H);
void setupMessageWindow(u32 Be_flg, u32 W, u32 H, u32 Col);
void soundEffect(u32 arg0, void *arg1);
extern u8 gMsgWinAnimState;
extern u8 gMsgWinAnimDir;

/**
 * Steps the message-window frame animation.  States 1-4 request a transition
 * (playing its sound effect first) and fall through into states 5-8, which set
 * the animation direction and move the frame rectangle toward its target size
 * with stepMessageFrameAnim; the window is set up once the frame has settled.
 * Returns 1 while the frame is still moving, and 0 when idle or finished.
 */
u32 animateMessageWindow(void) {
    u32 X;
    u32 Y;
    u32 W;
    u32 H;
    u32 nextState;

    switch (gMsgWinAnimState) {
    case 1:
        soundEffect(0x02060000, NULL);
    case 5:
        /* grow the frame to the message-box rectangle */
        gMsgWinAnimDir = 0;
        gMsgWinAnimState = 5;
        X = stepMessageFrameAnim(0x30, 0x8E, 0xF7, 0x57);
        if (X != 0) {
            return 1;
        }
        setupMessageWindow(1, 0xF7, 0x57, 0x80);
        goto Done;
    case 2:
        soundEffect(0x02070000, NULL);
    case 6:
        /* shrink the frame from the message-box rectangle */
        setupMessageWindow(0, 0, 0, 0x80);
        X = 0x30;
        Y = 0x8E;
        W = 0xF7;
        H = 0x57;
        gMsgWinAnimDir = 1;
        nextState = 6;
        goto Move;
    case 3:
        soundEffect(0x02060000, NULL);
    case 7:
        /* grow the frame to the large window rectangle */
        X = 0x10;
        Y = 0x15;
        W = 0xF0;
        H = 0x78;
        gMsgWinAnimDir = 0;
        nextState = 7;
        goto Move;
    case 4:
        soundEffect(0x02070000, NULL);
    case 8:
        /* shrink the frame from the large window rectangle */
        X = 0x10;
        Y = 0x15;
        W = 0xF0;
        H = 0x78;
        gMsgWinAnimDir = 1;
        nextState = 8;
    Move:
        gMsgWinAnimState = nextState;
        X = stepMessageFrameAnim(X, Y, W, H);
        if (X != 0) {
            return 1;
        }
        goto Done;
    default:
    Done:
        gMsgWinAnimState = 0;
        return 0;
    }
}
