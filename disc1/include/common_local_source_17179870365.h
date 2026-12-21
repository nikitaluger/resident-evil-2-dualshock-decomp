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

/* Strided column IR load/store: IR1-3 <-> elements 0,3,6 of a row-major s16 3x3 matrix buffer.
   Needed by setupEntityPartsMatrices (column-wise R * fm via gte_rtir) and the asm JointTrans siblings. */
#define gte_ldsvc(p) __asm__ volatile ("lhu $t4, 0(%0)\n\tlhu $t5, 6(%0)\n\tlhu $t6, 12(%0)\n\tmtc2 $t4, $9\n\tmtc2 $t5, $10\n\tmtc2 $t6, $11" :: "r" (p) : "$12", "$13", "$14")
#define gte_stsvc(p) __asm__ volatile ("mfc2 $t4, $9\n\tmfc2 $t5, $10\n\tmfc2 $t6, $11\n\tsh $t4, 0(%0)\n\tsh $t5, 6(%0)\n\tsh $t6, 12(%0)" :: "r" (p) : "$12", "$13", "$14")

/* SZ0 readback used by mizuDivMain (mizu water): target is mfc2 $t4,$19; sra $t4,$t4,2; sw $t4,0(p),
   not the prelude gte_stsz swc2-store form. Same context-macro precedent as gte_ldsvc/gte_stsvc above. */
#define gte_stsz0(p) __asm__ volatile ("mfc2 $t4, $19\n\tnop\n\tsra $t4, $t4, 2\n\tsw $t4, 0(%0)" :: "r" (p) : "$12")

/* Sort_poly_eff2 (func_800493A0): first SXSY triple stores use baked offsets
   8/0x14/0x20 from one base (FT4 xy slots), which no prelude form emits
   (gte_stsxy3 is 3-arg offset-0; gte_stsxy3c is 0/4/8). Same context-macro
   precedent as gte_ldsvc/gte_stsvc/gte_stsz0 above. */
#define gte_stsxy3_eff(p) __asm__ volatile ("swc2 $12, 8(%0)\n\tswc2 $13, 20(%0)\n\tswc2 $14, 32(%0)" :: "r" (p))

/* Diedemo cluster: SXSY store from $14 after prelude gte_rtps(). */
#define gte_stsxy2(p) __asm__ volatile ("swc2 $14, 0(%0)" :: "r" (p))

/* RotAverage4 (RotAverage4): plain cfc2 $31 flag getter and mfc2 $7 OTZ getter.
   Target ORs two cfc2 reads (after RTPT and after RTPS) into *arg9 and returns
   mfc2 $v0,$7 after avsz4. Prelude has no getter names (probed linker-unknown:
   gte_getflg/gte_getotz/gte_otz/gte_stflag...); gte_stflg stores via pointer
   (frame) and gte_stotz expands to a polling bbit placeholder. Same
   context-macro precedent as gte_stsz0 (mfc2 $19) above. */
#define gte_getflg(v) __asm__ volatile ("cfc2 %0, $31" : "=r" (v))
#define gte_getotz(v) __asm__ volatile ("mfc2 %0, $7" : "=r" (v))

/* RotAverage4 (RotAverage4): plain cfc2 $31 getter and mfc2 $7 OTZ getter.
   Target ORs two cfc2 reads (after RTPT and after RTPS) into *arg9 and returns
   mfc2 $v0,$7 after avsz4. Prelude has no getter names (probed linker-unknown:
   gte_getflg/gte_getotz/gte_otz/gte_stflag...); gte_stflg stores via pointer
   (frame) and gte_stotz expands to a polling bbit placeholder. Same
   context-macro precedent as gte_stsz0 (mfc2 $19) above. */
#define gte_getflg(v) __asm__ volatile ("cfc2 %0, $31" : "=r" (v))
#define gte_getotz(v) __asm__ volatile ("mfc2 %0, $7" : "=r" (v))

/* Standalone PsyQ libgte SetTransMatrix body (SetTransMatrix): translation words
   0x14/0x18/0x1C loaded into $t0-$t2 (all loads first), then ctc2 $5/$6/$7.
   Prelude gte_SetTransMatrix emits the inlined call-site form ($t4-$t6, third
   load interleaved; matches e.g. updateDieDemoCamera), which cannot reproduce this
   standalone shape. Same context-macro precedent as gte_ldsvc/gte_stsxy3_eff. */
#define gte_SetTransMatrix_lib(p) __asm__ volatile ("lw $t0, 0x14(%0)\n\tlw $t1, 0x18(%0)\n\tlw $t2, 0x1C(%0)\n\tctc2 $t0, $5\n\tctc2 $t1, $6\n\tctc2 $t2, $7" :: "r" (p) : "$8", "$9", "$10")

/* RotAverage4 (RotAverage4) register-pinned variants: target handwritten asm
   uses $t0/$t1/$t2 for the stack-arg screen pointers and $t0 for the second
   flag read. Plain copies allocate $v0/$v1/$a0.. in this compiler, so these
   pinned forms (register-asm temp in a statement expression, same trusted
   context-macro mechanism as gte_stsz0/gte_ldsvc above) load/get directly
   into the target registers; the assignment to the caller's variable is a
   coalesced copy. */
#define gte_getflg_t0(v) ({ register s32 _t asm("$8"); __asm__ volatile ("cfc2 %0, $31" : "=r" (_t)); (v) = _t; })
#define gte_ldarg_t0(p, a) ({ register void *_t asm("$8"); _t = (a); (p) = _t; })
#define gte_ldarg_t1(p, a) ({ register void *_t asm("$9"); _t = (a); (p) = _t; })
#define gte_ldarg_t2(p, a) ({ register s32 *_t asm("$10"); _t = (s32 *) (a); (p) = _t; })

#define gte_getflg_v1(v) ({ register s32 _t asm("$3"); __asm__ volatile ("cfc2 %0, $31" : "=r" (_t)); (v) = _t; })

/* Sqr0/Sqr12 libgte bodies (gteLightSqr0/gteLightSqr12): target stores via
 * $a1 (swc2 $25-$27,0/4/8($a1)) and returns arg1 with `addu $v0,$a1,$zero` in
 * the jr $ra delay slot. Prelude gte_stlvnl(arg1) lets gcc allocate arg1 to
 * $v0 (return-copy preference) and hoist the copy to the entry block. The
 * tied "+r" operand makes the return copy depend on this asm, so arg1 stays
 * in $a1 and the copy lands after the stores (delay-slot filled by reorg).
 * Same context-macro precedent as gte_stsz0/gte_ldsvc above. */
#define gte_stlvnl_tied(r) __asm__ volatile ("swc2 $25, 0(%0)\n\tswc2 $26, 4(%0)\n\tswc2 $27, 8(%0)" : "=r" (r) : "0" (r))
/* $a1-pinned variant of the above (same register-asm statement-expression
 * mechanism as gte_ldarg_t0/gte_getflg_t0): the store base must be $a1 in
 * gteLightSqr0/gteLightSqr12; the assignment back to r is a coalesced copy. */
#define gte_stlvnl_a1(r) ({ register s32 *_t asm("$5"); _t = (r); __asm__ volatile ("swc2 $25, 0(%0)\n\tswc2 $26, 4(%0)\n\tswc2 $27, 8(%0)" : "=r" (_t) : "0" (_t)); (r) = _t; })
/* Hazard nop between gte_ldlvl loads and sqr in gteLightSqr0 (sqr 0) and
 * gteLightSqr12 (sqr 1): prelude gte_sqr0_b/gte_sqr12_b emit sqr with no nop,
 * leaving the target's `nop` after the third lwc2 missing (score 120). */
#define gte_sqr0_bn() __asm__ volatile ("nop\n\tsqr 0")
#define gte_sqr12_bn() __asm__ volatile ("nop\n\tsqr 1")
/* Plain hazard nop (gas rejects `sqr 0` mnemonic; prelude emits sqr raw).
 * Use gte_nop() before gte_sqr0_b()/gte_sqr12_b(). */
#define gte_nop() __asm__ volatile ("nop")

/* Desld_init: a lui_at_zero() asm macro here was TRIED and REMOVED -- reorg in
 * gcc-2.7.2-psx never moves an asm insn into a jr $ra delay slot (volatile no-output
 * asm stayed lui;jr;nop; asm-with-output stayed put too, cf. gte_getflg). Do not
 * retry the asm-macro route for this fragment; it needs set_aside/boundary review. */

/* $t3/$a1 pinned variants of gte_ldarg_t0/t1/t2 above (same register-asm
   statement-expression mechanism): a standalone SDK transpose-style body
   keeps dst in $a1 for all stores and loads its word temps into
   $t1/$t2/$t3, which plain copies allocate to $a1/$a2/$v1 instead. */
#define gte_ldarg_t3(v, a) ({ register s32 _t asm("$11"); _t = (a); (v) = _t; })
#define gte_ldarg_a1(v, a) ({ register void *_t asm("$5"); _t = (a); (v) = _t; })

/* SZ0 getter (mfc2 $19) into an arbitrary variable, analogue of
   gte_getotz ($7): used when the readback feeds a return shift
   (mfc2 $v0,$19; jr $ra; sra $v0,$v0,2 in the delay slot) rather
   than the gte_stsz0 store form. */
#define gte_getsz0(v) __asm__ volatile ("mfc2 %0, $19" : "=r" (v))

/* ApplyMatrixSV (ApplyMatrixSV) standalone PsyQ libgte body: first row of SetRotMatrix
   loads 0/4/8/C/10($a0) into $t0-$t4 (all loads first), then ctc2 $0-$4. Prelude
   gte_SetRotMatrix interleaves loads/ctcs in $t4-$t6 and cannot reproduce it. Same
   context-macro precedent as gte_SetTransMatrix_lib above. */
#define gte_SetRotMatrix_lib(p) __asm__ volatile ("lw $t0, 0(%0)\n\tlw $t1, 4(%0)\n\tlw $t2, 8(%0)\n\tlw $t3, 12(%0)\n\tlw $t4, 16(%0)\n\tctc2 $t0, $0\n\tctc2 $t1, $1\n\tctc2 $t2, $2\n\tctc2 $t3, $3\n\tctc2 $t4, $4\n\t" :: "r" (p) : "$8", "$9", "$10", "$11", "$12")

/* $a2-pinned stsv store for ApplyMatrixSV: target mfc2 $9-$11 into $t0-$t2, sh to
   0/2/4($a2), return copy addu $v0,$a2 in jr delay slot. Prelude gte_stsv lets gcc
   hoist return copy to $v0 (stores via $v0). $a2 register-asm tied form (same
   mechanism as gte_stlvnl_a1) keeps base in $a2. */
#define gte_stsv_a2(r) ({ register void *_t asm("$6"); _t = (r); __asm__ volatile ("mfc2 $t0, $9\n\tmfc2 $t1, $10\n\tmfc2 $t2, $11\n\tsh $t0, 0(%0)\n\tsh $t1, 2(%0)\n\tsh $t2, 4(%0)" : "=r" (_t) : "0" (_t) : "$8", "$9", "$10"); (r) = _t; })

/* Return-copy for ApplyMatrixSV (ApplyMatrixSV): target is addu $v0,$a2,$zero BEFORE
   jr $ra with a nop delay slot, i.e. reorg did not fill the delay slot with the copy.
   A plain `return r/out` either hoists the copy to entry (return out) or lands it in
   the delay slot (return r). Emitting the copy as a volatile asm with output pinned
   to $v0 (input pinned to $a2, same register-asm statement-expression mechanism as
   gte_ldarg_a1/gte_stlvnl_a1) keeps it before jr $ra: reorg never moves an asm insn
   into a jr delay slot (cf. Desld_init note above). */
#define gte_move_v0_a2(v, r) ({ register void *_t asm("$2"); register void *_s asm("$6"); _s = (r); __asm__ volatile ("addu $v0, $a2, $zero" : "=r" (_t) : "r" (_s)); (v) = _t; })

/* RotAverageNclip3 (rotAverageNclip3) pinned readbacks, analogues of gte_getflg_t0/gte_getotz:
   target reads flag into $t1 (cfc2 $31) before the nclip flag store, MAC0 into $v0
   (mfc2 $24, the bgtz condition/return value), and OTZ into $t0 (mfc2 $7) for its store. */
#define gte_getflg_t1(v) ({ register s32 _t asm("$9"); __asm__ volatile ("cfc2 %0, $31" : "=r" (_t)); (v) = _t; })
#define gte_getotz_t0(v) ({ register s32 _t asm("$8"); __asm__ volatile ("mfc2 %0, $7" : "=r" (_t)); (v) = _t; })
#define gte_getmac0(v) __asm__ volatile ("mfc2 %0, $24" : "=r" (v))

/* RotAverageNclip3 stores: swc2 $12 to arg3 ($a3), $13/$14/$8 (IR0) to the $t0/$t1/$t2
   stack-arg pointers. Prelude stsxy3 forms cover only $12-$14 offset triples. */
#define gte_stsxy3_nclip(p3, p4, p5, p6) __asm__ volatile ("swc2 $12, 0(%0)\n\tswc2 $13, 0(%1)\n\tswc2 $14, 0(%2)\n\tswc2 $8, 0(%3)" :: "r" (p3), "r" (p4), "r" (p5), "r" (p6))
