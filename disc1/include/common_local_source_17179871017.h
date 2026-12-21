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

/* readSeqDeltaTime matched byte-identically; it reads a packed byte stream and returns a scaled value. */
s32 readSeqDeltaTime(s32 arg0, s16 arg1);

/* dmaSetChannelHandler matched byte-identically: table base dmaChannelHandlers, flags pointer pDmaIrqControl.
 * pDmaIrqControl must point to volatile s32, or reorg moves the flags store into the jump delay slot. */
extern volatile s32 *pDmaIrqControl;
extern s32 dmaChannelHandlers[];

/* Same reorg rule as pDmaIrqControl: the store stays before jr $ra only through a
 * volatile pointer (spuSetAccessDelay matched byte-identically this way). */
extern volatile s32 *pSpuAccessDelay;

/* Same reorg rule: stores stay before branch/jr delay slots only through a volatile pointer. */
extern volatile s32 *gSpuDmaCtrl;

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

typedef struct S_func_8004C858_arg0 {
    /* 0x00 */ u8 pad0[0x84];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 pad88[0x4];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u16 unk_90;
    /* 0x92 */ u16 unk_92;
    /* 0x94 */ u8 pad94[0x84];
    /* 0x118 */ s16 unk_118;
    /* 0x11A */ s16 unk_11A;
} S_func_8004C858_arg0;

typedef struct S_func_8004C858_arg2 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
} S_func_8004C858_arg2;

void scaCalcRectAxisPushOut(S_func_8004C858_arg0 *arg0, s32 arg1, S_func_8004C858_arg2 *arg2);

/* Prototypes verified by scaCheckRectAxis (matched byte-identically). Note getMatrixAxisYaw
 * returns u32: on a 0,1,2 switch that gives an equality chain, not a signed slti split. */
s32 scaGetFloorLowY(void *arg0);
int scaGetTypeHeight(void *pSca_dat);
u32 getMatrixAxis(s32 *pM);
u32 getMatrixAxisYaw(s32 *arg0);
s32 getRectRegionCode(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* openRodemTerminal matched: arg0 is s32 (plain addu copy, no andi), though only stored to a byte. */
void openRodemTerminal(s32 arg0, s32 arg1);

/* Confirmed by seqNoteOn call site: only 2 args passed (arg1,arg2). */
s32 svmVSetUp(s32 arg0, s16 arg1);

/* buildVertexArrays matched byte-identically (115 insns); verified offsets for the 80019xxx mesh cluster. */
typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} S19628VertCtx;

typedef struct {
    S19628VertCtx *arr0;
    void *pad04;
    S19628VertCtx *arr1;
} S19628InnerCtx;

typedef struct {
    u8 pad00[8];
    S19628InnerCtx *inner;
} S19628Arg1Ctx;

typedef struct {
    u16 idx;
    u16 pad;
} S19628IdxCtx;

typedef struct {
    u8 pad00[2];
    u16 count;
    S19628VertCtx *f04;
    S19628VertCtx *f08;
    S19628VertCtx *f0C;
    S19628VertCtx *f10;
    u16 off14[3];
    u16 pad1A;
    S19628VertCtx *f1C;
    S19628VertCtx *f20;
    S19628VertCtx *f24;
    u8 pad28[4];
    u16 off2C[3];
    u16 pad32;
    S19628IdxCtx *idx;
} S19628Arg2Ctx;

/* get_mode matched byte-identically: GPU draw-mode (0xE100xxxx) builder, three s32 args. */
s32 get_mode(s32 arg0, s32 arg1, s32 arg2);

/* PSX pad driver work object, one per controller (offsets verified by padUpdateState,
 * padSetupStep and _padStartCom shapes). 0x3C points at the raw packet just received and
 * 0x30 at its processed copy of packetLen bytes; 0x46 is the protocol state, 0xE8 the pad
 * mode nibble and 0xE6 the 16-bit config value read back from the pad. */
typedef struct PadWork {
    u8 pad00[0x14];
    s32 unk14;
    s32 (*handler)(void *);
    u8 pad1C[0x14];
    u8 *outBuf;
    u8 pad34[0x2];
    u8 unk36;
    u8 unk37;
    u8 pad38[0x4];
    u8 *inBuf;
    u8 pad40[0x4];
    u8 packetLen;
    u8 pad45[1];
    u8 state;
    s8 unk47;
    u8 pad48[1];
    s8 unk49;
    u8 unk4A;
    u8 pad4B[0x5];
    u8 unk50;
    u8 pad51[0x97];
    u8 mode;
} PadWork;
