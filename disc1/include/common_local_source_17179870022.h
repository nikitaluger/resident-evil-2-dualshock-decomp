/* context.h for Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1): shared by every function. Agents grow it with edit_context:
 * add a prototype or struct the moment you work one out, so the next function benefits. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

/* This game keeps small globals (8 bytes or less) in $gp-relative small data. Declare those here WITHOUT
 * `extern` (for example `s32 D_8001B278;`): then the compiler reads them through $gp, like the game does.
 * With `extern`, it builds the full address instead and the function can't match. */

u8 *cdIntToBcdPos(s32 arg0, u8 *arg1);

/* dmaSetChannelHandler matched byte-identically: table base dmaChannelHandlers, flags pointer pDmaIrqControl.
 * pDmaIrqControl must point to volatile s32, or reorg moves the flags store into the jump delay slot. */
extern volatile s32 *pDmaIrqControl;
extern s32 dmaChannelHandlers[];

/* Same reorg rule as pDmaIrqControl: the store stays before jr $ra only through a
 * volatile pointer (spuSetAccessDelay matched byte-identically this way). */
extern volatile s32 *pSpuAccessDelay;

/* setMaxVoice verified by a byte-identical match: parameter is u8 (target starts with
 * andi $v1,$a0,0xFF, a zero-extension). gSvMaxVoice is a byte global the game addresses
 * absolutely (lui/sb), so it stays `extern` here rather than $gp-relative. */
extern u8 gSvMaxVoice;
u32 setMaxVoice(u8 arg0);

extern u16 Room_player_flg[];

/* vsyncService: timer/GPU sync helper. pGpuStatus/pTimer1Counter are pointers to hw regs. */
extern volatile s32 *pGpuStatus;
extern volatile s32 *pTimer1Counter;
extern s32 lastTimer1Value;
extern s32 lastVsyncCount;
extern volatile s32 vsyncCount;
s32 waitForVsync(s32 arg0, s32 arg1);
s32 vsyncService(s32 arg0);
