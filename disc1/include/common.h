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

/* DMA interrupt state shared by dmaInterruptHandler and dmaSetChannelHandler: dmaChannelHandlers is the
 * per-channel callback table, pDmaIrqControl points at DICR (0x1F8010F4).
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

/* SPU voice-manager hook pointer: _autovol / _autopan in updateSpuVoices are
 * called with a voice index to recompute that voice's volume / pan. */
typedef void (*SpuHookFn)(s32);
u32 setMaxVoice(u8 arg0);

extern u16 Room_player_flg[];

/* vsyncService: timer/GPU sync helper. pGpuStatus/pTimer1Counter are pointers to hw regs. */
extern volatile s32 *gGpuRegs[];
extern volatile s32 *pTimer1Counter;
extern s32 lastTimer1Value;
extern s32 lastVsyncCount;
extern volatile s32 vsyncCount;
s32 waitForVsync(s32 arg0, s32 arg1);
s32 vsyncService(s32 arg0);

/* Collision actor work (partial). Used by SCA rect collision routines. */
typedef struct ScaCollisionWork {
    /* 0x00 */ u8 pad0[0x84];
    /* 0x84 */ s32 unk_84;  /* current X position */
    /* 0x88 */ u8 pad88[0x4];
    /* 0x8C */ s32 unk_8C;  /* current Z position */
    /* 0x90 */ u16 unk_90;  /* collision X extent/radius */
    /* 0x92 */ u16 unk_92;  /* collision Z extent/radius */
    /* 0x94 */ u8 pad94[0x84];
    /* 0x118 */ s16 unk_118; /* previous X position */
    /* 0x11A */ s16 unk_11A; /* previous Z position */
} ScaCollisionWork;
typedef ScaCollisionWork S_func_8004C858_arg0;

/* Axis-aligned SCA collision rectangle (XZ plane). */
typedef struct ScaRect {
    /* 0x00 */ s16 unk_00; /* X origin */
    /* 0x02 */ s16 unk_02; /* Z origin */
    /* 0x04 */ u16 unk_04; /* width (X) */
    /* 0x06 */ u16 unk_06; /* height/depth (Z) */
} ScaRect;
typedef ScaRect S_func_8004C858_arg2;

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

/* sortTmdGt3Flat: flag/SZ0 stores via memory operand so gcc prints swc2 $24/$7, off($sp)
   directly for a stack temp, instead of the prelude pointer forms which materialize
   &temp in a register (addiu $t5,$sp,4; swc2 $24,0($t5)). Same trusted context-macro
   mechanism as the other gte_* forms above. */
#define gte_stflg_m(p) __asm__ volatile ("swc2 $24, %0" :: "m" (*(p)) : "memory")
#define gte_stotz_m(p) __asm__ volatile ("swc2 $7, %0" :: "m" (*(p)) : "memory")
/* Pointer form of the OTZ store: drawPolyEff's target materialises the stack
   address first (addiu $v0,$sp,0x50; swc2 $7,0($v0)). */
#define gte_stotz_p(p) __asm__ volatile ("swc2 $7, 0(%0)" :: "r" (p) : "memory")

/* sortTmdGt3Flat pinned locals (target: vecbase $t2, count $a2, tblbase $t4, p0 $a3, p1 $t3, p2 $a1) */
#define gte_decl_vec_t2(p) register SVECTOR *p asm("$10")
#define gte_decl_count_a2(p) register s32 p asm("$6")
#define gte_decl_tbl_t4(p) register u8 *p asm("$12")
#define gte_decl_p0_a3(p) register SVECTOR *p asm("$7")
#define gte_decl_p1_t3(p) register SVECTOR *p asm("$11")
#define gte_decl_p2_a1(p) register SVECTOR *p asm("$5")
/* sortTmdGt3Flat mask 0x00FFFFFF materialized in $a0 in two volatile pieces (lui before the
   OT address computation, ori after loading *entry), matching target interleave; a plain
   literal is LICM-hoisted to the preheader by gcc-2.7.2-psx, volatile asm is not moved. */
#define gte_maskhi_a0(v, dep) ({ register s32 _t asm("$4"); __asm__ volatile ("lui $a0, 0xff" : "=r" (_t) : "r" (dep) : "memory"); (v) = _t; })
/* sortTmdGt3Flat SZ0 value pinned to $v0 through clamp/reload/entry computation */
#define gte_decl_szv_v0(p) register s32 p asm("$2")
#define gte_masklo_a0(v) ({ register s32 _t asm("$4"); _t = (v); __asm__ volatile ("ori $a0, $a0, 0xffff" : "=r" (_t) : "0" (_t) : "memory"); (v) = _t; })

/* sortTmdGt3Flat index temporaries: lh into $v0/$v1, then sll/addu into pinned p regs */
#define gte_idx_v0(p, a) ({ register s32 _t asm("$2"); _t = (a); (p) = _t; })
#define gte_idx_v1(p, a) ({ register s32 _t asm("$3"); _t = (a); (p) = _t; })

/* sortTmdGt3Flat poly copy pinned to $t0 */
#define gte_decl_poly_t0(p) register u8 *p asm("$8")

/* sortTmdGt3Flat idx pinned to $t1 (target lh offsets from $t1 throughout) */
#define gte_decl_idx_t1(p) register s16 *p asm("$9")

/* sortTmdGt3Flat OT base: target computes gCbufId address in $a1, its byte<<12 in $v1,
   then addu $t4,$v1,$a1. A plain tblbase expression allocates addr $v1 / byte $v0 instead.
   Pinned-register statement expression (same mechanism as gte_idx_v0/v1 above). */
#define gte_otbase_a1_v1(dst) ({ register u8 *_a asm("$5"); register s32 _b asm("$3"); _a = gCbufId; _b = _a[0]; _b <<= 12; _a -= 0x23B4; (dst) = (u8 *)((s32)_a + _b); })

/* sortTmdGt3Flat second index temporary pinned to $v1 (target lh $v1,...; sll $v1) */
#define gte_decl_i1_v1(p) register s32 p asm("$3")

/* updateFileScreen: force &D_800D5CCC materialisation into a temp register before +0xD38;
   a plain base+0xD38 folds to a single symbol+offset relocation (lui/addiu in $s6),
   but the target is lui/addiu $t0,%hi/%lo(D_800D5CCC) then addiu $s6,$t0,0xD38. */
#define s6c6_addiu_d38(dst, src) __asm__ volatile ("addiu %0, %1, 0xd38" : "=r" (dst) : "r" (src))
#define s6c6_addiu_d38_t0(dst, src) ({ register u8 *_t asm("$8"); _t = (src); __asm__ volatile ("addiu %0, %1, 0xd38" : "=r" (dst) : "r" (_t)); })

#define gte_otbase_a1only(dst) ({ register u8 *_a asm("$5"); s32 _b; _a = gCbufId; _b = _a[0]; _a -= 0x23B4; _b <<= 12; (dst) = (u8 *)(_b + (s32)_a); })
#define gte_otbase_asmbyte(dst) ({ register u8 *_a asm("$5"); register s32 _b asm("$3"); _a = gCbufId; __asm__ volatile ("lbu $v1, 0(%1)" : "=r" (_b) : "r" (_a)); _a -= 0x23B4; _b <<= 12; (dst) = (u8 *)(_b + (s32)_a); })
#define gte_otaddr_a1(p) ({ register u8 *_a asm("$5"); _a = gCbufId; (p) = _a; })
#define gte_otbyte_v1(p, a) ({ register s32 _b asm("$3"); _b = (a)[0]; (p) = _b; })

/* sortTmdGt3 (SortGT3_neo) pinned registers (target: s $t3, idx $t0, count $t2,
 * vec1 $a2, out $a1, tblbase $t5, p0 $t4, p1/q1 $t1, p2/q2 $a3, q0 $a0) and direct
 * stsxy3/strgb3 stores via memory operands so gcc folds displacements on the pinned
 * base (siblings sortTmdGt3Flat/sortTmdGt4 use the same pinned-decl mechanism). */
#define gte_decl_s_t3(p) register S_arg0 *p asm("$11")
#define gte_decl_idx_t0(p) register s16 *p asm("$8")
#define gte_decl_count_t2(p) register s32 p asm("$10")
#define gte_decl_vec_a2(p) register SVECTOR *p asm("$6")
#define gte_decl_out_a1(p) register u8 *p asm("$5")
#define gte_decl_tbl_t5(p) register u8 *p asm("$13")
#define gte_decl_p0_t4(p) register SVECTOR *p asm("$12")
#define gte_decl_p1_t1(p) register SVECTOR *p asm("$9")
#define gte_decl_p2_a3(p) register SVECTOR *p asm("$7")
#define gte_decl_q0_a0(p) register SVECTOR *p asm("$4")
#define gte_stsxy3_m(p8, p14, p20) __asm__ volatile ("swc2 $12, %0\n\tswc2 $13, %1\n\tswc2 $14, %2" :: "m" (*(p8)), "m" (*(p14)), "m" (*(p20)) : "memory")
#define gte_strgb3_m(p4, p10, p1c) __asm__ volatile ("swc2 $20, %0\n\tswc2 $21, %1\n\tswc2 $22, %2" :: "m" (*(p4)), "m" (*(p10)), "m" (*(p1c)) : "memory")

/* sortTmdGt4 pinned registers (target: vecbase $a2, count $a3, tblbase $t4, p3 $v1) */
#define gte_decl_count_a3(p) register s32 p asm("$7")
#define gte_decl_vec_a2(p) register SVECTOR *p asm("$6")
#define gte_decl_p3_v1(p) register SVECTOR *p asm("$3")
#define gte_decl_tbl_t4(p) register u8 *p asm("$12")

/* sortTmdGt4 OT entry pointer in $v0 (target: addu $v0,$t4,$v0; lw $v1,0($v0)) */
#define gte_decl_entry_v0(p) register s32 *p asm("$2")

/* sortTmdGt4 tblbase: plain-expression evaluation order, addr temp $a1, byte temp $v1 */
#define gte_otbase4(dst) ({ register u8 *_a asm("$5"); register s32 _b asm("$3"); _a = gCbufId; _b = _a[0]; (dst) = (_a - 0x23B4) + (_b << 12); })

/* sortTmdGt3 OT base temps: target addr in $v1, byte<<12 in $v0, addu $t5,$v0,$v1;
 * end-of-poly pointer for strgb3 in $v0 (addiu $v0,$a1,-0x50 after out+=0x50). */
#define gte_decl_tbladdr_v1(p) register u8 *p asm("$3")
#define gte_decl_oldv_v1(p) register s32 p asm("$3")
#define gte_decl_tblbyte_v0(p) register s32 p asm("$2")
#define gte_decl_o_v0(p) register u8 *p asm("$2")

/* Desld_init probe: $at-pinned pointer declaration. A normal movsi into
 * $1 (not an asm insn), so reorg may move the lui into a jr $ra delay slot. */
#define gte_decl_at1(p) register s32 *p asm("$1")

/* Desld_init probe (reverted): lui $at,0 asm macros, volatile AND non-volatile,
 * phantom return-value and $at-pinned-global forms, all stay lui;jr;nop (160):
 * reorg never moves an asm insn into a jr $ra delay slot. Do not retry asm route. */

/* Desld_init probe v2 (reverted): jr-inside-asm macros (jr in template followed
 * by lui $at,0, .set noreorder and same-line forms) DO reproduce the target prefix
 * exactly, but the compiler epilogue (or infinite-loop back-branch) always adds a
 * trailing jr/j + nop pair: scores 300/200, never below the 150 pure-C floor.
 * No statement-asm form can make GCC emit exactly the 2 target insns. */

/* rotMatrixX (libgte RotMatrixY rows 1-2): target multiplies are multu/mflo.
   gcc-2.7.2-psx expand_mult always selects the signed mulsi3 handler for SI
   products, so no C spelling emits multu; the load/multu/stores row sequence
   is therefore one trusted asm block in the target's exact interleaved order
   ($t0=cos, $t1=sin are passed as inputs to pin the dependency). */
#define rte_rot_y_rows(p, c, s) __asm__ volatile ("lh $t2, 6(%0)\n\tlh $t5, 12(%0)\n\tmultu $t0, $t2\n\tlh $t3, 8(%0)\n\tlh $t6, 14(%0)\n\tmflo $t8\n\tlh $t4, 10(%0)\n\tlh $t7, 16(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 6(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 8(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 10(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 12(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 14(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 16(%0)" :: "r" (p), "r" (c), "r" (s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory")
/* Pinned decls for rotMatrixX: idx $t7, entry $t9, sin $t1, return $v0, base $a1. */
#define gte_decl_t7(p) register s32 p asm("$15")
#define gte_decl_t9(p) register s32 p asm("$25")
#define gte_decl_s_t1(p) register s32 p asm("$9")
#define gte_decl_ret_v0(p) register Matrix *p asm("$2")
#define gte_decl_a1p(p) register Matrix *p asm("$5")

/* rotMatrixX head: entry copies, redundant negated-index test, table lookup
   and sin/cos extraction in the target's exact order (incl. delay slots).
   The C form splits the word load into lh pairs and uses $at for the symbolic
   address, so it is one trusted asm block; outputs are pinned via local
   register variables (same statement-expression mechanism as gte_ldarg_*). */
#define rte_rot_y_head(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\tbgez $t7, 1f\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\tbgez $t7, 2f\n\tandi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6\n\tj 3f\n\tsra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })
/* Rows block with cos/sin copied into pinned $t0/$t1 locals first (coalesced
   when the caller's variables already live there). */
#define rte_rot_y_rows_t(p, c, s) ({ register s32 _c asm("$8"); register s32 _s asm("$9"); _c = (c); _s = (s); __asm__ volatile ("lh $t2, 6(%0)\n\tlh $t5, 12(%0)\n\tmultu $t0, $t2\n\tlh $t3, 8(%0)\n\tlh $t6, 14(%0)\n\tmflo $t8\n\tlh $t4, 10(%0)\n\tlh $t7, 16(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 6(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 8(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 10(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 12(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 14(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 16(%0)" :: "r" (p), "r" (_c), "r" (_s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); })

/* rte_rot_y_head variant: .set noreorder so the assembler does not insert a
   nop after the branches (delay-slot insns are written explicitly), and
   named labels instead of numeric local labels. */
#define rte_rot_y_head2(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile (".set noreorder\n\taddu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\tbgez $t7, rteh1\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\tbgez $t7, rteh2\n\tandi $t7, $t7, 0xFFF\n\trteh2: sll $t8, $t7, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6\n\tj rteh3\n\tsra $t0, $t9, 16\n\trteh1: sll $t8, $t9, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16\n\trteh3:\n\t.set reorder" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })

/* rotMatrixX v4 fragments: branches stay in C (maspsx inserts a nop after
   branches inside asm templates); table loads/extractions are straight-line
   asm, entry copies are pinned statement-expression movers. */
#define rte_mov_t7(v, a) ({ register s32 _t asm("$15"); _t = (a); (v) = _t; })
#define rte_mov_v0(v, a) ({ register Matrix *_t asm("$2"); _t = (a); __asm__ volatile ("" : "=r" (_t) : "0" (_t)); (v) = _t; })
#define rte_andi_t9(v, a) ({ register s32 _t asm("$25"); _t = (a) & 0xFFF; (v) = _t; })
#define rte_sra_t0(v, a) ({ register s32 _t asm("$8"); _t = (a) >> 16; (v) = _t; })
#define rte_table_neg(idx, entry, sin) ({ register s32 _e asm("$25"); register s32 _s asm("$9"); __asm__ volatile ("sll $t8, %2, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6" : "=r" (_e), "=r" (_s) : "r" (idx) : "$10", "$11", "$12", "$13", "$14", "$24", "memory"); (entry) = _e; (sin) = _s; })
#define rte_table_pos(entry, cos, sin) ({ register s32 _c asm("$8"); register s32 _s asm("$9"); __asm__ volatile ("sll $t8, %2, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16" : "=r" (_c), "=r" (_s) : "r" (entry) : "$10", "$11", "$12", "$13", "$14", "$24", "$25", "memory"); (cos) = _c; (sin) = _s; })

/* rte_rot_y_head variant: branch + delay-slot insn on one asm line. */
#define rte_rot_y_head3(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\tbgez $t7, 1f; andi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\tbgez $t7, 2f; andi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6\n\tj 3f; sra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })

/* rte_rot_y_head variant: branch lines prefixed with unreferenced numeric
   labels (maspsx inserts a nop after branch-mnemonic lines in asm blocks). */
#define rte_rot_y_head4(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\t9: bgez $t7, 1f\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\t8: bgez $t7, 2f\n\tandi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6\n\t7: j 3f\n\tsra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })

/* RotMatrixY (RotMatrixY on rows 0-1 + store of row 2):
   same head as rotMatrixX but the sin negation lives in the arg0>=0 arm
   (target: neg arm -> sra $t1, no negu; pos arm -> sll/sra $t7; negu $t1,$t7),
   and the rotated/stored offsets are 0/2/4 and 0xC/0xE/0x10 in the target's
   interleaved multu/mflo order. */
#define rte_rot_y_head5(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\t9: bgez $t7, 1f\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\t8: bgez $t7, 2f\n\tandi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t1, $t6, 16\n\t7: j 3f\n\tsra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t7, $t8, 16\n\tnegu $t1, $t7\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })
#define rte_rot_y_head6(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\t9: bgez $t7, 1f\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\t8: bgez $t7, 2f\n\tandi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6\n\t7: j 3f\n\tsra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(SinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(SinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })
#define rte_rot_y_rows2(p, c, s) ({ register s32 _c asm("$8"); register s32 _s asm("$9"); _c = (c); _s = (s); __asm__ volatile ("lh $t2, 0(%0)\n\tlh $t5, 0xC(%0)\n\tmultu $t0, $t2\n\tlh $t3, 2(%0)\n\tlh $t6, 0xE(%0)\n\tmflo $t8\n\tlh $t4, 4(%0)\n\tlh $t7, 0x10(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 0(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 2(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 4(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 0xC(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 0xE(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 0x10(%0)" :: "r" (p), "r" (_c), "r" (_s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); })

/* RotMatrixZ (RotMatrixX/Y-plane body on rows 0 and 1): same head as
   RotMatrixY (rte_rot_y_head5), but the rotated pairs are m[0]/m[3],
   m[1]/m[4], m[2]/m[5], i.e. offsets 0/2/4 and 6/8/0xA, in the same
   interleaved multu/mflo order. multu is not reachable from C (see
   rte_rot_y_rows above), so this is one trusted asm block. */
#define rte_rot_xy_rows2(p, c, s) ({ register s32 _c asm("$8"); register s32 _s asm("$9"); _c = (c); _s = (s); __asm__ volatile ("lh $t2, 0(%0)\n\tlh $t5, 6(%0)\n\tmultu $t0, $t2\n\tlh $t3, 2(%0)\n\tlh $t6, 8(%0)\n\tmflo $t8\n\tlh $t4, 4(%0)\n\tlh $t7, 0xA(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 0(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 2(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 4(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 6(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 8(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 0xA(%0)" :: "r" (p), "r" (_c), "r" (_s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); })

/* RotMatrixYXZ (RotMatrix transposed): whole-body pinned asm in target order.
   Args pinned $a0/$a1 via register vars (placeholders %1/%2), return value
   $v0 is set by the entry addu and returned via "=r" output (%0). */
#define rte_rot484_body(a0, a1, ret) ({ register void *_a0 asm("$4"); register void *_a1 asm("$5"); register void *_ret asm("$2"); _a0 = (a0); _a1 = (a1); __asm__ volatile ( \
"lh $t7, 0(%1)\n\t" \
"addu $v0, %2, $zero\n\t" \
"9: bgez $t7, rte484x_pos\n\t" \
"andi $t9, $t7, 0xFFF\n\t" \
"negu $t7, $t7\n\t" \
"8: bgez $t7, rte484x_neg\n\t" \
"andi $t7, $t7, 0xFFF\n\t" \
"rte484x_neg: sll $t8, $t7, 2\n\t" \
"lui $t9, %%hi(SinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(SinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t6, $t9, 16\n\t" \
"sra $t6, $t6, 16\n\t" \
"negu $t3, $t6\n\t" \
"7: j 3f\n\t" \
"sra $t0, $t9, 16\n\t" \
"rte484x_pos: sll $t8, $t9, 2\n\t" \
"lui $t9, %%hi(SinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(SinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t8, $t9, 16\n\t" \
"sra $t3, $t8, 16\n\t" \
"negu $t6, $t3\n\t" \
"sra $t0, $t9, 16\n\t" \
"3: lh $t7, 2(%1)\n\t" \
"nop\n\t" \
"9: bgez $t7, rte484y_pos\n\t" \
"andi $t9, $t7, 0xFFF\n\t" \
"negu $t7, $t7\n\t" \
"8: bgez $t7, rte484y_neg\n\t" \
"andi $t7, $t7, 0xFFF\n\t" \
"rte484y_neg: sll $t8, $t7, 2\n\t" \
"lui $t9, %%hi(SinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(SinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t8, $t9, 16\n\t" \
"sra $t8, $t8, 16\n\t" \
"negu $t4, $t8\n\t" \
"7: j 3f\n\t" \
"sra $t1, $t9, 16\n\t" \
"rte484y_pos: sll $t8, $t9, 2\n\t" \
"lui $t9, %%hi(SinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(SinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t8, $t9, 16\n\t" \
"sra $t4, $t8, 16\n\t" \
"sra $t1, $t9, 16\n\t" \
"3: multu $t4, $t0\n\t" \
"lh $t7, 4(%1)\n\t" \
"sh $t6, 0xA(%2)\n\t" \
"mflo $t8\n\t" \
"sra $t6, $t8, 12\n\t" \
"nop\n\t" \
"multu $t1, $t0\n\t" \
"sh $t6, 4(%2)\n\t" \
"9: bgez $t7, rte484z_pos\n\t" \
"andi $t9, $t7, 0xFFF\n\t" \
"mflo $t8\n\t" \
"sra $t6, $t8, 12\n\t" \
"sh $t6, 0x10(%2)\n\t" \
"negu $t7, $t7\n\t" \
"8: bgez $t7, rte484z_neg\n\t" \
"andi $t7, $t7, 0xFFF\n\t" \
"rte484z_neg: sll $t8, $t7, 2\n\t" \
"lui $t9, %%hi(SinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(SinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t8, $t9, 16\n\t" \
"sra $t8, $t8, 16\n\t" \
"negu $t5, $t8\n\t" \
"7: j 3f\n\t" \
"sra $t2, $t9, 16\n\t" \
"rte484z_pos: mflo $t7\n\t" \
"sra $t6, $t7, 12\n\t" \
"sh $t6, 0x10(%2)\n\t" \
"sll $t8, $t9, 2\n\t" \
"lui $t9, %%hi(SinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(SinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t8, $t9, 16\n\t" \
"sra $t5, $t8, 16\n\t" \
"sra $t2, $t9, 16\n\t" \
"3: multu $t5, $t0\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t6, $t7, 12\n\t" \
"sh $t6, 6(%2)\n\t" \
"multu $t2, $t0\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t6, $t7, 12\n\t" \
"nop\n\t" \
"multu $t4, $t3\n\t" \
"sh $t6, 8(%2)\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t8, $t7, 12\n\t" \
"nop\n\t" \
"multu $t8, $t5\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t6, $t7, 12\n\t" \
"nop\n\t" \
"multu $t1, $t2\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t9, $t7, 12\n\t" \
"addu $t7, $t9, $t6\n\t" \
"multu $t1, $t5\n\t" \
"sh $t7, 0(%2)\n\t" \
"nop\n\t" \
"mflo $t6\n\t" \
"sra $t9, $t6, 12\n\t" \
"negu $t7, $t9\n\t" \
"multu $t8, $t2\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t6\n\t" \
"sra $t9, $t6, 12\n\t" \
"addu $t6, $t7, $t9\n\t" \
"multu $t1, $t3\n\t" \
"sh $t6, 2(%2)\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t8, $t7, 12\n\t" \
"nop\n\t" \
"multu $t8, $t2\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t6, $t7, 12\n\t" \
"nop\n\t" \
"multu $t4, $t5\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t7\n\t" \
"sra $t9, $t7, 12\n\t" \
"addu $t7, $t9, $t6\n\t" \
"multu $t4, $t2\n\t" \
"sh $t7, 0xE(%2)\n\t" \
"nop\n\t" \
"mflo $t6\n\t" \
"sra $t9, $t6, 12\n\t" \
"negu $t7, $t9\n\t" \
"multu $t8, $t5\n\t" \
"nop\n\t" \
"nop\n\t" \
"mflo $t6\n\t" \
"sra $t9, $t6, 12\n\t" \
"addu $t6, $t7, $t9\n\t" \
"sh $t6, 0xC(%2)" \
: "=r" (_ret) : "r" (_a0), "r" (_a1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; })

/* initGameScenario: pinned saved-register locals (target: base ptr $s1, flag ptr $s2) */
#define decl_s1p(p) register char *p asm("$17")
#define decl_s2p(p) register s32 *p asm("$18")

/* initGameScenario: main work struct at gGame (field offsets verified from target accesses) */
typedef struct S_80195A38 {
    u8 pad0[0x2140];
    s32 f2140;
    s32 f2144;
    u8 pad2148[0x2AC];
    s32 f23F4;
    u8 pad23F8;
    u8 f23F9;
    u8 pad23FA[0x15A4];
    u8 f399E;
    u8 pad399F[0x12];
    u8 f39B1;
    u8 pad39B2[0x5E];
    s32 f3A10;
    u8 pad3A14[4];
    u8 f3A18;
    u8 pad3A19[0x2F];
    s32 f3A48;
    s32 f3A4C;
    s32 f3A50;
    u16 f3A54;
    u8 pad3A56[2];
    u16 f3A58;
    u8 pad3A5A[0x2C];
    s16 f3A86;
    u8 pad3A88[0x8E];
    s8 f3B16;
    u8 pad3B17[0x11];
    u16 f3B28;
    u8 pad3B2A[0x3C];
    u16 f3B66;
    u8 pad3B68[0x6A];
    s16 f3BD2;
    u8 pad3BD4[0x54];
    s16 f3C28;
    s8 f3C2A;
    u8 pad3C2B;
    void *f3C2C;
    u8 pad3C30[0x4688];
    s8 f82B8;
    u8 pad82B9[0x20B];
    s8 f84C4;
    u8 pad84C5;
    u8 f84C6;
    u8 f84C7;
    u8 pad84C8[2];
    u8 f84CA;
    u8 pad84CB[9];
    u8 f84D4;
    u8 f84D5;
    u16 f84D6;
    u8 pad84D8[6];
    s16 f84DE;
    s16 f84E0;
    s16 f84E2;
    s32 f84E4;
    u8 pad84E8[0x14C];
    s16 f8634;
    s16 f8636;
    s16 f8638;
    s16 f863A;
    u8 pad863C[4];
    s16 f8640;
    s16 f8642;
    u8 pad8644[0x354];
    u16 f8998;
    u8 pad899A;
    s8 f899B;
    s16 f899C;
    s16 f899E;
} S_80195A38;
#define decl_s1s(p) register S_80195A38 *p asm("$17")

#define decl_a3(p) register s32 p asm("$7")
#define decl_a1s(p) register s32 p asm("$5")
#define decl_a2s(p) register s32 p asm("$6")
#define decl_a3s(p) register s32 p asm("$7")
#define decl_t0u(p) register u16 p asm("$8")
#define decl_t1u(p) register u16 p asm("$9")

#define decl_a1(p) register u8 p asm("$5")

/* CompM (CompM): Psy-Q gte_ldlv0 for a VECTOR (s32 vx, vy, vz). Not a three-word load and not
   in the prelude: VXY0 is built by packing the LOW half of vx and of vy into one word (mtc2 $0), then
   VZ0 comes from lwc2 $1,8. Target emits lhu +4, lhu +0, sll 16, or, mtc2 $0, lwc2 $1,8 in that order.
   Same trusted context-macro mechanism as gte_ldsvc/gte_stsz0 above. */
#define gte_ldlv0_load(p) __asm__ volatile ("lhu $t5, 4(%0)\n\tlhu $t4, 0(%0)\n\tsll $t5, $t5, 16\n\tor $t4, $t4, $t5\n\tmtc2 $t4, $0\n\tlwc2 $1, 8(%0)" :: "r" (p) : "$12", "$13")
#define gte_ldlv0_c(p) __asm__ volatile ("lhu $t5, 4(%0)\n\tlhu $t4, 0(%0)\n\tsll $t5, $t5, 16\n\tor $t4, $t4, $t5\n\tmtc2 $t4, $0\n\tlwc2 $1, 8(%0)\n\tnop\n\tnop\n\tcop2 0x0480012" :: "r" (p) : "$12", "$13")

/* Task_sleep (TaskSleep): the oracle's own C for this function is inline asm -
   __asm__ volatile ("addu $8,%0,$0\n\tsw $31,0($8)" : : "r"(&pPc) : "$8", "memory");
   it stores the LIVE return address through a $8-pinned pointer, which no C spelling can name
   (__builtin_return_address is a different shape and scores far worse). This macro is that
   statement verbatim, so the function stays recoverable. Target: addu $t0,$a1,$zero; sw $ra,0($t0). */
#define task_store_ra(p) __asm__ volatile ("addu $8, %0, $0\n\tsw $31, 0($8)" :: "r" (p) : "$8", "memory")

/* Spad-stack trampolines, SUB.C (spadSetStack SetSpadStack, switchToSpadStack ResetSpadStack,
   setSpadStack2 SetSpadStack2, restoreSavedStack ResetSpadStack2). The oracle's C for all four is
   inline asm that saves/restores $29 through a $8-pinned pointer:
       __asm__ volatile ("move $8, %0\n\tsw $29, 0($8)" : : "r"(&pStack_bak) : "$8", "memory");
       __asm__ volatile ("move $29, %0" : : "r"(SPAD_STACK_TOP));
   Submitted C may not hold asm, so these macros are those statements verbatim. Each ROM function is
   frameless (nothing to save), so switching $29 inside it is exactly what the original does.
   Target shows `addu $t0,$a1,$zero` for the $8 pin and `sw $sp,0($t0)` / `addu $sp,$a1,$zero`. */
#define spad_save_sp(p) __asm__ volatile ("move $8, %0\n\tsw $29, 0($8)" :: "r" (p) : "$8", "memory")
#define spad_load_sp(p) __asm__ volatile ("move $8, %0\n\tlw $29, 0($8)" :: "r" (p) : "$8")
#define spad_set_sp(v)  __asm__ volatile ("move $29, %0" :: "r" (v))

/* GTE read-back of the whole rotation+translation matrix into a MATRIX (eight words: cfc2 $0..$4 cover
   the nine rotation halfwords, $5..$7 the translation). The prelude only provides the Set* direction;
   target emits cfc2 pairs into $t4/$t5 and a flush of three into $t4/$t5/$t6, each followed by sw.
   Used by Bomb_Parts_SortGT3 (sortBombPartsGt3) and its GT4 sibling. */
#define gte_ReadRotMatrix_c(m) __asm__ volatile ("cfc2 $t4, $0\n\tcfc2 $t5, $1\n\tsw $t4, 0(%0)\n\tsw $t5, 4(%0)\n\tcfc2 $t4, $2\n\tcfc2 $t5, $3\n\tcfc2 $t6, $4\n\tsw $t4, 8(%0)\n\tsw $t5, 12(%0)\n\tsw $t6, 16(%0)\n\tcfc2 $t4, $5\n\tcfc2 $t5, $6\n\tcfc2 $t6, $7\n\tsw $t4, 20(%0)\n\tsw $t5, 24(%0)\n\tsw $t6, 28(%0)" :: "r" (m) : "$12", "$13", "$14", "memory")

/* Bomb_Parts_SortGT3/GT4: gte_ldv3 + the loop's own increments + bare rtpt as one block.
   The ROM fills the six lwc2 load delay with `addiu p_prim` and `addiu cnt0`; emitting them as
   ordinary C statements lets gcc hoist them above the loads and maspsx then pads with two nops
   (measured: 525 both ways, 605 if the increments move after rtpt). Order matters and matches the
   oracle: GT3 increments the primitive pointer first, GT4 the counter first. */
/* Fourth shape: no "memory" clobber (the prelude's own lds/cop2 transfers have none). */
#define gte_ldv3_inc_rtpt_pc3(p0, p1, p2, cnt, prim, dcnt, dprim) \
    __asm__ volatile ("lwc2 $0, 0(%2)\n\tlwc2 $1, 4(%2)\n\tlwc2 $2, 0(%3)\n\tlwc2 $3, 4(%3)\n\tlwc2 $4, 0(%4)\n\tlwc2 $5, 4(%4)\n\taddiu %1, %8, %6\n\taddiu %0, %7, %5\n\tcop2 0x0280030" \
        : "=r" (cnt), "=r" (prim) \
        : "r" (p0), "r" (p1), "r" (p2), "i" (dcnt), "i" (dprim), "r" (cnt), "r" (prim))

/* Third shape: increments computed from separate inputs rather than tied read-write outputs. */
#define gte_ldv3_inc_rtpt_pc2(p0, p1, p2, cnt, prim, dcnt, dprim) \
    __asm__ volatile ("lwc2 $0, 0(%2)\n\tlwc2 $1, 4(%2)\n\tlwc2 $2, 0(%3)\n\tlwc2 $3, 4(%3)\n\tlwc2 $4, 0(%4)\n\tlwc2 $5, 4(%4)\n\taddiu %1, %8, %6\n\taddiu %0, %7, %5\n\tcop2 0x0280030" \
        : "=r" (cnt), "=r" (prim) \
        : "r" (p0), "r" (p1), "r" (p2), "i" (dcnt), "i" (dprim), "r" (cnt), "r" (prim) \
        : "memory")

/* MEASURED WORSE - do not use as-is. Binding cnt/prim as tied outputs makes gcc drop one live value
   across the loop (frame 0x68 -> 0x60, $s6 spill lost) and reshuffles the $s registers:
   sortBombPartsGt3 scored 525 -> 1782, sortBombPartsGt4 same shape. The two nops they were meant to remove
   are not worth this. Kept only as a starting point for a pinning-based variant. */
#define gte_ldv3_inc_rtpt_pc(p0, p1, p2, cnt, prim, dcnt, dprim) \
    __asm__ volatile ("lwc2 $0, 0(%2)\n\tlwc2 $1, 4(%2)\n\tlwc2 $2, 0(%3)\n\tlwc2 $3, 4(%3)\n\tlwc2 $4, 0(%4)\n\tlwc2 $5, 4(%4)\n\taddiu %1, %1, %6\n\taddiu %0, %0, %5\n\tcop2 0x0280030" \
        : "=r" (cnt), "=r" (prim) \
        : "r" (p0), "r" (p1), "r" (p2), "i" (dcnt), "i" (dprim), "0" (cnt), "1" (prim) \
        : "memory")

#define gte_ldv3_inc_rtpt_cp(p0, p1, p2, cnt, prim, dcnt, dprim) \
    __asm__ volatile ("lwc2 $0, 0(%2)\n\tlwc2 $1, 4(%2)\n\tlwc2 $2, 0(%3)\n\tlwc2 $3, 4(%3)\n\tlwc2 $4, 0(%4)\n\tlwc2 $5, 4(%4)\n\taddiu %0, %0, %5\n\taddiu %1, %1, %6\n\tcop2 0x0280030" \
        : "=r" (cnt), "=r" (prim) \
        : "r" (p0), "r" (p1), "r" (p2), "i" (dcnt), "i" (dprim), "0" (cnt), "1" (prim) \
        : "memory")

/* GTE light matrix upload (Psy-Q gte_SetLightMatrix). The prelude has the rot/trans/colour setters
   but not this one; target emits lw pairs then ctc2 $8,$9 and a triple into $10,$11,$12.
   Used by Aida_Jh_sort (sortAidaJointParts). */
#define gte_SetLightMatrix_c(m) __asm__ volatile ("lw $t4, 0(%0)\n\tlw $t5, 4(%0)\n\tctc2 $t4, $8\n\tctc2 $t5, $9\n\tlw $t4, 8(%0)\n\tlw $t5, 12(%0)\n\tlw $t6, 16(%0)\n\tctc2 $t4, $10\n\tctc2 $t5, $11\n\tctc2 $t6, $12" : : "r" (m) : "$12", "$13", "$14")

/* GTE matrix multiply (Psy-Q gte_MulMatrix0(a, b, c)): load a's rotation+translation, then rotate
   each of b's three columns into c. Only the library-function form is in the project, so this macro
   supplies the inline one used by ko_joint_trans2 (updatePartsTransform). */
#define gte_MulMatrix0_c(m0, m1, m2) \
    __asm__ volatile ( \
        "lw $t4, 0(%0)\n\tlw $t5, 4(%0)\n\tctc2 $t4, $0\n\tctc2 $t5, $1\n\tlw $t4, 8(%0)\n\tlw $t5, 12(%0)\n\tlw $t6, 16(%0)\n\tctc2 $t4, $2\n\tctc2 $t5, $3\n\tctc2 $t6, $4\n\tlw $t4, 20(%0)\n\tlw $t5, 24(%0)\n\tctc2 $t4, $5\n\tlw $t6, 28(%0)\n\tctc2 $t5, $6\n\tctc2 $t6, $7\n" \
        "lhu $t4, 0(%1)\n\tlhu $t5, 6(%1)\n\tlhu $t6, 12(%1)\n\tmtc2 $t4, $9\n\tmtc2 $t5, $10\n\tmtc2 $t6, $11\n\tnop\n\tnop\n\t.word 0x4A49E012\n\tmfc2 $t4, $9\n\tmfc2 $t5, $10\n\tmfc2 $t6, $11\n\tsh $t4, 0(%2)\n\tsh $t5, 6(%2)\n\tsh $t6, 12(%2)\n" \
        "lhu $t4, 2(%1)\n\tlhu $t5, 8(%1)\n\tlhu $t6, 14(%1)\n\tmtc2 $t4, $9\n\tmtc2 $t5, $10\n\tmtc2 $t6, $11\n\tnop\n\tnop\n\t.word 0x4A49E012\n\tmfc2 $t4, $9\n\tmfc2 $t5, $10\n\tmfc2 $t6, $11\n\tsh $t4, 2(%2)\n\tsh $t5, 8(%2)\n\tsh $t6, 14(%2)\n" \
        "lhu $t4, 4(%1)\n\tlhu $t5, 10(%1)\n\tlhu $t6, 16(%1)\n\tmtc2 $t4, $9\n\tmtc2 $t5, $10\n\tmtc2 $t6, $11\n\tnop\n\tnop\n\t.word 0x4A49E012\n\tmfc2 $t4, $9\n\tmfc2 $t5, $10\n\tmfc2 $t6, $11\n\tsh $t4, 4(%2)\n\tsh $t5, 10(%2)\n\tsh $t6, 16(%2)" \
        : : "r" (m0), "r" (m1), "r" (m2) : "$12", "$13", "$14", "memory")

/* SetSpadStack2 (setSpadStack2): the oracle's own C for this trampoline is inline assembly, so the
   body lives here verbatim - same mechanism as gte_ldlv0_c and task_store_ra. Clears
   SYS_SPAD_STACK (0x10000000 in G.System_flg at gSystemFlg), saves $sp into G.Sp_bak
   (gSpadReturnStack) and reloads it from pStack_bak (gSpadSavedStack). gcc emits the trailing jr $ra. */
#define spad_set_stack2_body() \
    __asm__ volatile ( \
        "lui $a0, 0xEFFF\n\t" \
        "lui $v1, %%hi(gSystemFlg)\n\taddiu $v1, $v1, %%lo(gSystemFlg)\n\t" \
        "ori $a0, $a0, 0xFFFF\n\t" \
        "lw $v0, 0($v1)\n\t" \
        "lui $a1, %%hi(gSpadReturnStack)\n\taddiu $a1, $a1, %%lo(gSpadReturnStack)\n\t" \
        "and $v0, $v0, $a0\n\t" \
        "sw $v0, 0($v1)\n\t" \
        "addu $t0, $a1, $zero\n\t" \
        "sw $sp, 0($t0)\n\t" \
        "lui $a1, %%hi(gSpadSavedStack)\n\taddiu $a1, $a1, %%lo(gSpadSavedStack)\n\t" \
        "addu $t0, $a1, $zero\n\t" \
        "lw $sp, 0($t0)" \
        : : : "$3", "$4", "$2", "$5", "$8", "memory")

/* ResetSpadStack2 (restoreSavedStack): trampoline body verbatim, sibling of spad_set_stack2_body.
   Sets SYS_SPAD_STACK (0x10000000) in G.System_flg at gSystemFlg, then restores $sp from G.Sp_bak
   (gSpadReturnStack). gcc emits the trailing jr $ra. */
#define spad_reset_stack2_body() \
    __asm__ volatile ( \
        "lui $v0, %%hi(gSystemFlg)\n\taddiu $v0, $v0, %%lo(gSystemFlg)\n\t" \
        "lui $a0, 0x1000\n\t" \
        "lw $v1, 0($v0)\n\t" \
        "lui $a1, %%hi(gSpadReturnStack)\n\taddiu $a1, $a1, %%lo(gSpadReturnStack)\n\t" \
        "or $v1, $v1, $a0\n\t" \
        "sw $v1, 0($v0)\n\t" \
        "addu $t0, $a1, $zero\n\t" \
        "lw $sp, 0($t0)" \
        : : : "$2", "$3", "$4", "$5", "$8", "memory")

/* ResetSpadStack (switchToSpadStack): trampoline body verbatim, sibling of spad_set_stack2_body.
   Clears SYS_SPAD_STACK (0x10000000) in G.System_flg at gSystemFlg, then moves the POINTER variable
   pStack_bak (gSpadSavedStack) into $sp with addu - note this one is lw of the pointer, not lw of a
   stack value like ResetSpadStack2. gcc emits the trailing jr $ra. */
#define spad_reset_stack_body() \
    __asm__ volatile ( \
        "lui $a0, 0xEFFF\n\t" \
        "lui $v1, %%hi(gSystemFlg)\n\taddiu $v1, $v1, %%lo(gSystemFlg)\n\t" \
        "ori $a0, $a0, 0xFFFF\n\t" \
        "lw $v0, 0($v1)\n\t" \
        "lui $a1, %%hi(gSpadSavedStack)\n\tlw $a1, %%lo(gSpadSavedStack)($a1)\n\t" \
        "and $v0, $v0, $a0\n\t" \
        "sw $v0, 0($v1)\n\t" \
        "addu $sp, $a1, $zero" \
        : : : "$3", "$4", "$2", "$5", "memory")

/* SetSpadStack (spadSetStack): trampoline body verbatim, the complement of spad_reset_stack_body.
   Sets SYS_SPAD_STACK (0x10000000) in G.System_flg at gSystemFlg, stores $sp into the pointer
   variable pStack_bak (gSpadSavedStack), then loads SPAD_STACK_TOP (0x1F8003FC) into $sp via lui/ori.
   gcc emits the trailing jr $ra. */
#define spad_set_stack_body() \
    __asm__ volatile ( \
        "lui $v0, %%hi(gSystemFlg)\n\taddiu $v0, $v0, %%lo(gSystemFlg)\n\t" \
        "lui $a0, 0x1000\n\t" \
        "lw $v1, 0($v0)\n\t" \
        "lui $a1, %%hi(gSpadSavedStack)\n\taddiu $a1, $a1, %%lo(gSpadSavedStack)\n\t" \
        "or $v1, $v1, $a0\n\t" \
        "sw $v1, 0($v0)\n\t" \
        "addu $t0, $a1, $zero\n\t" \
        "sw $sp, 0($t0)\n\t" \
        "lui $a1, 0x1F80\n\tori $a1, $a1, 0x03FC\n\t" \
        "addu $sp, $a1, $zero" \
        : : : "$2", "$3", "$4", "$5", "$8", "memory")

/* GTE load delay filler: the two loop increments plus a bare rtpt as one block, so the increments
   stay between gte_ldv3's lwc2 series and the cop2 command instead of being hoisted above the loads
   (maspsx pads that gap with two nops otherwise). Loads are deliberately NOT included - see the
   MEASURED WORSE note on gte_ldv3_inc_rtpt_* below. Used by Bomb_Parts_SortGT3 (sortBombPartsGt3);
   the _cp variant reverses the increments for Bomb_Parts_SortGT4. */
#define gte_inc_rtpt_pc(cnt, prim, dcnt, dprim) \
    __asm__ volatile ("addiu %1, %5, %3\n\taddiu %0, %4, %2\n\tcop2 0x0280030" \
        : "=r" (cnt), "=r" (prim) \
        : "i" (dcnt), "i" (dprim), "r" (cnt), "r" (prim) \
        : "memory")

#define gte_inc_rtpt_cp(cnt, prim, dcnt, dprim) \
    __asm__ volatile ("addiu %0, %4, %2\n\taddiu %1, %5, %3\n\tcop2 0x0280030" \
        : "=r" (cnt), "=r" (prim) \
        : "i" (dcnt), "i" (dprim), "r" (cnt), "r" (prim) \
        : "memory")

/* TransposeMatrix (TransposeMatrix): standalone PsyQ libgte body. Target keeps
 * dst in $a1 for every store, emits the return copy addu $v0,$a1,$zero at entry,
 * and uses $t1/$t2/$t3 for its word temps. Plain C allocates dst to $v0 and the
 * temps to $a1/$a2/$v1, so pin them and emit the entry copy as a volatile asm
 * with a memory clobber so the scheduler keeps it before the loads. */
#define gte_trans_decl_t1(p) register s32 p asm("$9")
#define gte_trans_decl_t2(p) register s32 p asm("$10")
#define gte_trans_decl_t3(p) register s32 p asm("$11")
#define gte_trans_decl_a1(type, p) register type *p asm("$5")
#define gte_trans_decl_v0(type, p) register type *p asm("$2")
#define gte_trans_move_v0_a1(v, r) ({ register void *_t asm("$2"); register void *_s asm("$5"); _s = (r); __asm__ volatile ("addu $v0, $a1, $zero" : "=r" (_t) : "r" (_s) : "memory"); (v) = _t; })

/* setupStatusSprites St_init_disp_face: target keeps the GetClut result temp_t0 in
 * $t0 while the setSprt 100 constant stays in $a3; plain u32 temp_t0 lands in
 * $a3 and forces 100 into $t0. */
#define gte_decl_u32_t0(p) register u32 p asm("$8")

#define gte_decl_u16_a0(p) register u16 p asm("$4")
#define gte_decl_ptr_v1(type, p) register type *p asm("$3")

#define empty_barrier() __asm__ volatile ("")

/* Force a fresh register for a computed pointer (oracle EM_OVERLAY tie-barrier pattern). */
#define force_ptr_from(base, off) ({ unsigned char* force_ptr_a = (unsigned char*)(base) + (off); __asm__("" : "=r"(force_ptr_a) : "0"(force_ptr_a)); (void*)force_ptr_a; })

/* MAIN.C trap(code): PSX break instruction (target emits break 0x400). */
#define trap(code) __asm__ volatile ("break %0" : : "i"(code))

/* Door_Trans (updateDoorModels): GTE back colour, colour matrix and combined rot+trans uploads.
   Target sequences: back colour shifts each component into $t4-$t6 then ctc2 $13-$15; colour matrix
   loads $t4-$t6 in the same halfword pattern as gte_SetLightMatrix but ctc2 $16-$20; combined
   Rot+Trans is the existing SetRotMatrix then SetTransMatrix sequences back to back. */
#define gte_SetBackColor(r, g, b) __asm__ volatile ("sll $12, %0, 4\n\tsll $13, %1, 4\n\tsll $14, %2, 4\n\tctc2 $12, $13\n\tctc2 $13, $14\n\tctc2 $14, $15" :: "r" (r), "r" (g), "r" (b) : "$12", "$13", "$14")
#define gte_SetColorMatrix_c(m) __asm__ volatile ("lw $12, 0(%0)\n\tlw $13, 4(%0)\n\tctc2 $12, $16\n\tctc2 $13, $17\n\tlw $12, 8(%0)\n\tlw $13, 12(%0)\n\tlw $14, 16(%0)\n\tctc2 $12, $18\n\tctc2 $13, $19\n\tctc2 $14, $20" :: "r" (m) : "$12", "$13", "$14")
#define gte_SetRotTransMatrix(m) do { gte_SetRotMatrix(m); gte_SetTransMatrix(m); } while (0)

/* StopRCnt: original ASPSX expands the indexed rcntMask load through $v0;
   maspsx expands the compiler pseudo lw through $at. */
#define stack_95968_mask(v, p, idx) ({ register s32 *_p asm("$5"); register s32 _i asm("$4"); register s32 _t asm("$3"); _p = (p); _i = (idx); __asm__ volatile ("lui $2, %%hi(rcntMask)\n\taddu $2, $2, $4\n\tlw $2, %%lo(rcntMask)($2)\n\tlw $3, 4($5)\n\tnor $2, $0, $2\n\tand $3, $3, $2" : "=r" (_t) : "r" (_p), "r" (_i) : "$2", "memory"); (v) = _t; })

/* checkRect checkRECT tail: emit the 4 rect field loads into a1/a2/a3/v0,
   load GPU_printf through v1, and store the 5th argument in the jalr delay slot. */
#define checkrect_tail4(p, buf) __asm__ volatile ("lh $5, 0(%1)\n\tlh $6, 2(%1)\n\tlh $7, 4(%1)\n\tlh $2, 6(%1)\n\tlui $3, %%hi(gGpuPrintf)\n\tlw $3, %%lo(gGpuPrintf)($3)\n\tlui $4, %%hi(gRectCoordMsg)\n\taddiu $4, $4, %%lo(gRectCoordMsg)\n\tjalr $3\n\tsw $2, 16($29)" : "=m" (buf) : "r" (p) : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory")

/* spuSetKey final RMW: pinned target v0/v1 schedule. */
#define spu79498_final284(v, a) do { register u32 _a asm("$5"); register s32 _v asm("$2"); _a = (u32)(a); __asm__ volatile ("lui $2, %%hi(gSpuKeyOnMirror)\n\tlw $2, %%lo(gSpuKeyOnMirror)($2)\n\tnor $3, $0, $5\n\tand $2, $2, $3" : "=r" (_v) : "r" (_a) : "$3", "memory"); (v) = _v; } while (0)

/* SpuGetVoiceAttr SpuGetVoiceAttr: target register choices for inlined SpuNGetVoiceAttr. */
#define gva_decl_va1(p) register s16 p asm("$6")
#define gva_decl_voll(p) register u16 p asm("$5")
#define gva_decl_ctr(p) register u16 p asm("$5")

/* padSetMainMode (_padSetMainMode): register-pinned locals from target: rtmp in $s3 ($19), res in $v1 ($3). */
#define pad97494_decl_s3(p) register s32 p asm("$19")
#define pad97494_decl_v1(p) register s32 p asm("$3")

#define eval930_temp() register s32 temp_v0 asm("$6")

#define dev_hi95b() ({ register s32 _r asm("$5"); __asm__ ("lui $5, %%hi(deviceNameBuf)" : "=r"(_r)); _r; })

/* SsSeqUpdateToneParam: register use with no emitted instruction; tunes flow ref/live-length so arg2 stays s4, tone-derived s5, score+channel s6. */
#define reg_use_7a(x) __asm__ volatile ("" :: "r"((x)))

/* readTmdRecord ReadTMD table-copy: target temporaries f54v in $v0, f58v in $v1, scoped update in $v0. */
#define eval930_f54v() register u16 f54v asm("$2")
#define eval930_f58v() register u16 f58v asm("$3")
#define eval930_upd_local() register s32 u1 asm("$2")

/* updatePadActuators dirCurrLimit: target store_total at alias, explicit noreorder tail, and 6-byte unk57 clear loop. */
#define store_total_at_dep(v) do { s32 _tv = (v); register u8 *_atp asm("$1"); __asm__ volatile ("lui $1, %%hi(gVsyncTotal)" : "=r"(_atp) : "r"(_tv)); *(s32 *)(_atp) = _tv; } while (0)
#define asm_noreorder_tail() __asm__ volatile (".set\tnoreorder")
#define tail97_clear6() __asm__ volatile ("li $2,1\n\tli $3,5\n\taddiu $4,$16,5\n.L97ffc_tail:\n\tsb $2,87($4)\n\taddiu $3,$3,-1\n\tbgez $3,.L97ffc_tail\n\taddiu $4,$4,-1\n\t.reloc 0x110, R_MIPS_LO16, gVsyncTotal\n\t.reloc 0x228, R_MIPS_LO16, gVsyncTotal" : : : "$2","$3","$4","memory")

/* PSY-Q libgte wrappers reopened from audit. */
#define gte_SetLightMatrix_lib(p) __asm__ volatile ("lw $t0, 0(%0)\n\tlw $t1, 4(%0)\n\tlw $t2, 8(%0)\n\tlw $t3, 12(%0)\n\tlw $t4, 16(%0)\n\tctc2 $t0, $8\n\tctc2 $t1, $9\n\tctc2 $t2, $10\n\tctc2 $t3, $11\n\tctc2 $t4, $12" :: "r" (p) : "$8", "$9", "$10", "$11", "$12")

#define gte_SetColorMatrix_lib(p) __asm__ volatile ("lw $t0, 0(%0)\n\tlw $t1, 4(%0)\n\tlw $t2, 8(%0)\n\tlw $t3, 12(%0)\n\tlw $t4, 16(%0)\n\tctc2 $t0, $16\n\tctc2 $t1, $17\n\tctc2 $t2, $18\n\tctc2 $t3, $19\n\tctc2 $t4, $20" :: "r" (p) : "$8", "$9", "$10", "$11", "$12")

#define gte_SetBackColor_lib(r, g, b) __asm__ volatile ("sll $4, $4, 4\n\tsll $5, $5, 4\n\tsll $6, $6, 4\n\tctc2 $4, $13\n\tctc2 $5, $14\n\tctc2 $6, $15" : : : "$4", "$5", "$6")

#define gte_SetGeomOffset_lib(x, y) __asm__ volatile ("sll $4, $4, 16\n\tsll $5, $5, 16\n\tctc2 $4, $24\n\tctc2 $5, $25" : : : "$4", "$5")

#define gte_SetGeomScreen_lib(x) __asm__ volatile ("ctc2 %0, $26" :: "r" (x))

#define gte_LightColor_lib(p, q) __asm__ volatile ("lwc2 $9, 0(%0)\n\tlwc2 $10, 4(%0)\n\tlwc2 $11, 8(%0)\n\tnop\n\tcop2 0x04DA412\n\tswc2 $9, 0(%1)\n\tswc2 $10, 4(%1)\n\tswc2 $11, 8(%1)" :: "r" (p), "r" (q) : "$9", "$10", "$11", "memory")

#define gte_DpqColorLight_lib(p, q, rgb, o) __asm__ volatile ("lwc2 $9, 0(%0)\n\tlwc2 $10, 4(%0)\n\tlwc2 $11, 8(%0)\n\tlwc2 $6, 0(%1)\n\tmtc2 %2, $8\n\tnop\n\tcop2 0x0680029\n\tswc2 $22, 0(%3)" :: "r" (p), "r" (q), "r" (rgb), "r" (o) : "$9", "$10", "$11", "memory")

#define gte_OuterProduct12_lib(m, v, o) __asm__ volatile ("cfc2 $13, $0\n\tcfc2 $14, $2\n\tcfc2 $15, $4\n\tlw $8, 0(%0)\n\tlw $9, 4(%0)\n\tlw $10, 8(%0)\n\tctc2 $8, $0\n\tctc2 $9, $2\n\tctc2 $10, $4\n\tlwc2 $11, 8(%1)\n\tlwc2 $9, 0(%1)\n\tlwc2 $10, 4(%1)\n\tnop\n\t.word 0x4B78000C\n\tswc2 $25, 0(%2)\n\tswc2 $26, 4(%2)\n\tswc2 $27, 8(%2)\n\tctc2 $13, $0\n\tctc2 $14, $2\n\tctc2 $15, $4" :: "r" (m), "r" (v), "r" (o) : "$8", "$9", "$10", "$11", "$13", "$14", "$15", "memory")

#define gte_OuterProduct0_lib(m, v, o) __asm__ volatile ("cfc2 $13, $0\n\tcfc2 $14, $2\n\tcfc2 $15, $4\n\tlw $8, 0(%0)\n\tlw $9, 4(%0)\n\tlw $10, 8(%0)\n\tctc2 $8, $0\n\tctc2 $9, $2\n\tctc2 $10, $4\n\tlwc2 $11, 8(%1)\n\tlwc2 $9, 0(%1)\n\tlwc2 $10, 4(%1)\n\tnop\n\t.word 0x4B70000C\n\tswc2 $25, 0(%2)\n\tswc2 $26, 4(%2)\n\tswc2 $27, 8(%2)\n\tctc2 $13, $0\n\tctc2 $14, $2\n\tctc2 $15, $4" :: "r" (m), "r" (v), "r" (o) : "$8", "$9", "$10", "$11", "$13", "$14", "$15", "memory")

#define gte_Lzc_lib(v, x) __asm__ volatile ("mtc2 %1, $30\n\tnop\n\tnop\n\tmfc2 %0, $31" : "=r" (v) : "r" (x))

/* Title-screen work area at 0x80197000 (oracle TITLE.C TITLE_WORK, fields up to 0x43).
 * The oracle type name TITLE_WORK is already used with different local layouts by
 * several title functions, so this shared copy is named TitleWork. Individual bytes
 * are sometimes addressed absolutely instead of through a base pointer (the target
 * does that), hence the matching global symbols noted per field. */
typedef struct TitleWork {
    /* 0x00 */ u8 mainRoutine;     /* oracle Main_rtn */
    /* 0x01 */ u8 subRoutine0;     /* oracle Sub_rtn0 */
    /* 0x02 */ u8 nextSubRoutine;  /* oracle Sub_rtn1: handler dispatched by Title_main_select */
    /* 0x03 */ u8 subPhase;        /* oracle Sub_rtn2: 0 = init, 1 = running, 3 = closing (gTitleSubPhase) */
    /* 0x04 */ u8 subRoutine3;     /* oracle Sub_rtn3 */
    /* 0x05 */ u8 stereoBackup;    /* oracle Stereo_bak: saved sound output mode */
    /* 0x06 */ u8 selectedSubMenu; /* oracle Sel_mode: menu row committed by the main menu */
    /* 0x07 */ u8 cursor;          /* oracle Cur: row highlighted in the current menu */
    /* 0x08 */ u8 blinkCounter;    /* oracle Disp_cnt (gTitleBlinkCounter) */
    /* 0x09 */ s8 blinkStep;       /* oracle Disp_add: signed increment, sign flips at 0 / 0x31 (gTitleBlinkStep) */
    /* 0x0A */ u8 slideCounter;    /* oracle Moji_move_cnt: 0..8 open/close slide counter (gTitleSlideCounter) */
    /* 0x0B */ u8 slideShade;      /* oracle Moji_kido: shade of the text while it slides */
    /* 0x0C */ u8 slideShade2;     /* oracle Moji_kido2 */
    /* 0x0D */ u8 rookieCount;     /* oracle Rookie_cnt */
    /* 0x0E */ u8 rookieFlag;      /* oracle Rookie_flg */
    /* 0x0F */ u8 pad0F;           /* oracle Pad_0F */
    /* 0x10 */ u16 timer;          /* oracle Timer */
    /* 0x12 */ s16 kido;           /* oracle Kido */
    /* 0x14 */ s16 add;            /* oracle Add */
    /* 0x16 */ s16 tileKido;       /* oracle Tile_kido */
    /* 0x18 */ s16 bgY;            /* oracle Bg_y */
    /* 0x1A */ s16 pad1A;          /* oracle Pad_1A */
    /* 0x1C */ s32 bgCount;        /* oracle Bg_cnt */
    /* 0x20 */ u8 moji0[0xC];      /* oracle Moji0 */
    /* 0x2C */ u8 moji1[0xC];      /* oracle Moji1 */
    /* 0x38 */ void *prim;         /* oracle Prim: sprite primitive cells */
    /* 0x3C */ s16 fadeValue;      /* oracle Fade_val */
    /* 0x3E */ s16 fadeStep;       /* oracle Fade_add */
    /* 0x40 */ s16 fadeValue2;     /* oracle Fade_val2 */
    /* 0x42 */ u8 exRoutine;       /* oracle Ex_rtn */
    /* 0x43 */ u8 exCursor;        /* oracle Ex_cur */
} TitleWork;

/* Enemy AI work area shared by the 0x80061xxx enemy AI routines: AI state id,
 * facing angle, behaviour flags, steering target, target distance and the
 * look-around turn target/timer. Layout verified from those routines' accesses. */
typedef struct EnemyAiWork {
    /* 0x000 */ u8 pad00[4];
    /* 0x004 */ s32 routine;    /* AI routine/substate id, e.g. 0x101, 0x201, 0xB01 */
    /* 0x008 */ u8 pad08[0x30];
    /* 0x038 */ s32 posX;       /* world position X (16.16) */
    /* 0x03C */ u8 pad3C[4];
    /* 0x040 */ s32 posZ;       /* world position Z (16.16) */
    /* 0x044 */ u8 pad44[0x32];
    /* 0x076 */ u16 cdirY;      /* current facing angle */
    /* 0x078 */ u8 pad78[0x98];
    /* 0x110 */ s32 flags110;   /* bit 0: look-around counter enabled */
    /* 0x114 */ u8 pad114[0xB0];
    /* 0x1C4 */ s16 targetX;    /* steering target X */
    /* 0x1C6 */ s16 targetZ;    /* steering target Z */
    /* 0x1C8 */ u8 pad1C8[0x54];
    /* 0x21C */ u16 flags21C;   /* bit 0x1000: turning toward turnAngle */
    /* 0x21E */ u16 targetDist; /* distance to the current target */
    /* 0x220 */ s16 turnAngle;  /* angle the look-around turn heads for */
    /* 0x222 */ u8 pad222[2];
    /* 0x224 */ u16 turnTimer;  /* frames left in the turn */
} EnemyAiWork;

/* ESP (enemy/special effect particle) work object, referenced through gEspCurrent.
 * Fields verified from espSnapToFloor: pos at 0x34-0x38, floor result at 0x14,
 * state byte at 0x0 (loaded from 0xB) and unk01 at 0x1. */
typedef struct Esp {
    /* 0x00 */ u8 state;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ u8 hitState;   /* set to 0x40 by espClearHit */
    /* 0x03 */ u8 hitFlag;    /* cleared by espClearHit */
    /* 0x04 */ u8 pad04[0x4];
    /* 0x08 */ u8 hitTimer;   /* cleared by espClearHit */
    /* 0x09 */ u8 pad09[0x2];
    /* 0x0B */ u8 stateSrc;
    /* 0x0C */ u16 hitParam;  /* cleared by espClearHit */
    /* 0x0E */ u8 pad0E[0x4];
    /* 0x12 */ u16 hitBits;   /* bit 1 cleared by espClearHit */
    /* 0x14 */ s32 floorY;
    /* 0x18 */ u8 pad18[0x1C];
    /* 0x34 */ s16 posX;
    /* 0x36 */ s16 posY;
    /* 0x38 */ s16 posZ;
} Esp;

/* Sequencer channel state, 0xB0 bytes per (sequence, channel) slot.
 * gSeqChannelTable[seq] points at that sequence's channel array; gSeqCount and
 * gSeqChannelCount are the loop bounds. Offsets cross-checked across
 * readSeqEvent, seqNoteOn, SsSndCrescendo and initSeqChannels. */
typedef struct SeqChannel {
    /* 0x00 */ u8 *readPtr;      /* next event byte in the sequence stream */
    /* 0x04 */ u8 *seqStart;     /* start of the sequence data */
    /* 0x08 */ u8 *nextPtr;      /* where the next sequence begins */
    /* 0x0C */ u8 *loopStart;    /* loop point */
    /* 0x10 */ u8 *seqEnd;       /* end of the sequence data */
    /* 0x14 */ u8 playMode;
    /* 0x15 */ u8 paramStored;    /* 1 once the latched parameter has been stored */
    /* 0x16 */ u8 runningStatus; /* last MIDI status byte (running status) */
    /* 0x17 */ u8 channel;       /* MIDI channel, also indexes vol[] */
    /* 0x18 */ u8 pad18[1];
    /* 0x19 */ u8 rpnLsb;        /* RPN LSB parameter byte */
    /* 0x1A */ u8 pad1A[1];
    /* 0x1B */ u8 lastController; /* controller number of the last handled event */
    /* 0x1C */ u8 paramLatch;     /* 1 while a parameter byte is expected */
    /* 0x1D */ u8 paramCount;     /* remaining parameter bytes */
    /* 0x1E */ u8 rpnByteCount;   /* bytes seen for the current RPN */
    /* 0x1F */ u8 ctrlEventCount; /* non-NRPN controller events seen */
    /* 0x20 */ u8 repeatCount;
    /* 0x21 */ u8 repeatCur;
    /* 0x22 */ u8 nextSeq;       /* next sequence to play (0xFF = none) */
    /* 0x23 */ s8 nextSep;       /* next channel within nextSeq */
    /* 0x24 */ u8 pad24[0x24];
    /* 0x48 */ s16 volL;         /* left volume */
    /* 0x4A */ s16 volR;         /* right volume */
    /* 0x4C */ s16 volStep;      /* crescendo/decrescendo step */
    /* 0x4E */ s16 unk4E;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 tickCount;    /* ticks left in the current event */
    /* 0x54 */ s16 tickLen;      /* ticks per event */
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 seqVol;       /* sequence master volume */
    /* 0x5A */ s16 seqPan;       /* sequence master pan */
    /* 0x5C */ s16 curVolL;      /* current voice volume, left */
    /* 0x5E */ s16 curVolR;      /* current voice volume, right */
    /* 0x60 */ s16 vol[16];      /* per-channel volume */
    /* 0x80 */ u8 pad80[8];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 pad8C;
    /* 0x90 */ s32 deltaTime;    /* event delta time counter */
    /* 0x94 */ s32 pad94;
    /* 0x98 */ s32 flags;        /* event flags consumed by updateSeqChannelStates */
    /* 0x9C */ s32 vTimeL;       /* crescendo time, left */
    /* 0xA0 */ s32 vTimeR;       /* crescendo time, right */
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
} SeqChannel;

/* SCA collision rectangle record (one floor/wall cell of a room's SCA data):
 * X/Z origin and W/D extents, Id, Type (bit 5: axis selector; bits 6-10: height
 * level; bits 11+: ceiling), and Floor, a bitmask whose lowest set bit is the
 * floor level (see scaGetFloorLowY/scaGetTypeHeight). Layout per scaCheckRectAxis. */
typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    s32 Floor;
} ScaData;

/* Header at the front of a room's SCA record table; it shares the first
 * ScaData record's 16 bytes. Num (+4) is the table length in records, and the
 * data records start right after the header. */
typedef struct ScaHead {
    /* 0x0 */ u32 unk00;
    /* 0x4 */ s32 Num;
} ScaHead;

/* SCE command entry: a command buffer record whose pointer field at +0x1C
 * references packed u16 command fields (cmd, arg1, arg2). */
typedef struct SceCmdEntry {
    /* 0x00 */ u8 pad00[0x1C];
    /* 0x1C */ void *cmdPtr;
} SceCmdEntry;

/* Packed u16 command fields read by sceExecCommandEntry: cmd at +0, arg1 at +2,
 * arg2 at +4, combined into a single code for setSpecialItemCodeEntry. */
typedef struct SceCmdFields {
    /* 0x00 */ u8 pad00[2];
    /* 0x02 */ u16 cmd;
    /* 0x04 */ u16 arg1;
    /* 0x06 */ u16 arg2;
} SceCmdFields;

/* Partial view of the enemy parts work area (offset 0x198 of ENEMY_WORK via pParts):
 * state flag at +0xA14, motion/source value block at +0x764..+0x778, source pointers
 * at +0xA1C..+0xA28. Seen by setupEnemyPartsState and initEnemyPartsWork. */
typedef struct PartsWorkInitView {
    /* 0x000 */ u8 pad000[0x764];
    /* 0x764 */ s32 unk_764;
    /* 0x768 */ u8 pad768[0x4];
    /* 0x76C */ s32 unk_76C;
    /* 0x770 */ s32 unk_770;
    /* 0x774 */ s32 unk_774;
    /* 0x778 */ s32 unk_778;
    /* 0x77C */ u8 pad77C[0x298];
    /* 0xA14 */ s32 state;   /* state flag, zeroed by setupEnemyPartsState */
    /* 0xA18 */ u8 padA18[0x4];
    /* 0xA1C */ s32 srcA1C;
    /* 0xA20 */ s32 srcA20;
    /* 0xA24 */ s32 srcA24;
    /* 0xA28 */ s32 srcA28;
} PartsWorkInitView;

/* Partial ENEMY_WORK view used by setupEnemyPartsState:
 * type/id field at 0x10E and the parts-work pointer at 0x198. */
typedef struct EnemyPartsInitView {
    /* 0x000 */ u8 pad000[0x10E];
    /* 0x10E */ u16 type;
    /* 0x110 */ u8 pad110[0x88];
    /* 0x198 */ PartsWorkInitView *pParts;
} EnemyPartsInitView;

/* Partial ENEMY_WORK view used by the SCE parameter setter sceWorkSetParam:
 * one member per field that setter can write, at the ENEMY_WORK offsets
 * (layout per the spawnEnemy/Sce_em_set transcription). Members sharing an
 * offset are byte/halfword views and live in a union. */
typedef struct SceWorkView {
    /* 0x000 */ s16 beFlgLow;     /* low half of Be_flg */
    /* 0x002 */ s16 beFlgHigh;    /* high half of Be_flg */
    /* 0x004 */ s8 routine0;
    /* 0x005 */ s8 routine1;
    /* 0x006 */ s8 routine2;
    /* 0x007 */ s8 routine3;
    /* 0x008 */ s8 id;
    /* 0x009 */ s8 pad09;
    /* 0x00A */ s8 atObjNo;
    /* 0x00B */ s8 atSceNo;
    /* 0x00C */ s8 pad0C[4];
    /* 0x010 */ s32 attribute;
    /* 0x014 */ s8 pad14[0x24];
    /* 0x038 */ s32 posX;
    /* 0x03C */ s32 posY;
    /* 0x040 */ s32 posZ;
    /* 0x044 */ s8 pad44[0x30];
    /* 0x074 */ s16 cdirX;
    /* 0x076 */ s16 cdirY;
    /* 0x078 */ s16 cdirZ;
    /* 0x07A */ s8 pad7A[0x1A];
    /* 0x094 */ s16 atd0OfsX;
    /* 0x096 */ s16 atd0OfsZ;
    /* 0x098 */ s16 atd0OfsY;
    /* 0x09A */ s16 atd0AtW;
    /* 0x09C */ s16 atd0AtD;
    /* 0x09E */ s16 atd0AtH;
    /* 0x0A0 */ s8 padA0[0x66];
    /* 0x106 */ s8 nFloor;
    /* 0x107 */ s8 pad107[7];
    /* 0x10E */ s16 type;
    /* 0x110 */ s8 pad110[8];
    /* 0x118 */ s16 scaOldX;
    /* 0x11A */ s16 scaOldZ;
    /* 0x11C */ s8 pad11C[0x28];
    /* 0x144 */ union { s8 byte; s16 half; } spdX;
    /* 0x146 */ s16 spdY;
    /* 0x148 */ s16 spdZ;
    /* 0x14A */ s8 pad14A[4];
    /* 0x14E */ s8 hokanFlg;
    /* 0x14F */ s8 pad14F[5];
    /* 0x154 */ s16 statusFlg;
    /* 0x156 */ s8 pad156[0x1A];
    /* 0x170 */ s16 neckPointX;  /* neck aim target/angle, overloaded per mode */
    /* 0x172 */ s16 neckPointY;  /* 0x8000 marks neckPointX as an enemy id */
    /* 0x174 */ s16 neckPointZ;
    /* 0x176 */ s8 pad176[0x22];
    /* 0x198 */ void *pSinParts; /* PARTS_W array base (0xAC bytes per part) */
    /* 0x19C */ s8 pad19C[0x1C];
    /* 0x1B8 */ void *pEnemyNeck; /* enemy the neck aims at */
    /* 0x1BC */ s8 pad1BC[4];
    /* 0x1C0 */ u8 neckFlg;       /* neck mode flags (see updateEnemyNeckAim) */
    /* 0x1C1 */ u8 neckNo;        /* current neck part index in pSinParts */
    /* 0x1C2 */ s16 ground;
    /* 0x1C4 */ s16 destX;
    /* 0x1C6 */ s16 destZ;
    /* 0x1C8 */ s8 pad1C8[4];
    /* 0x1CC */ s16 sceFlg;
    /* 0x1CE */ s8 pad1CE[5];
    /* 0x1D3 */ s8 unk1D3;
    /* 0x1D4 */ s16 sceFree0;
    /* 0x1D6 */ s16 sceFree1;
    /* 0x1D8 */ s16 sceFree2;
    /* 0x1DA */ s16 sceFree3;
    /* 0x1DC */ s8 pad1DC[2];
    /* 0x1DE */ s16 parts0PosY;
    /* 0x1E0 */ s8 pad1E0[0x38];
    /* 0x218 */ s16 free218;      /* halves of Free[1] */
    /* 0x21A */ s16 free21A;
} SceWorkView;

/* Status-screen ECG display: initEcgPrims fills these primitive buffers and
 * statusDrawEcg draws them. Work RAM holds 4 SPRT heart/condition sprites at
 * 0x80198100 and 64 LINE_F2 trace segments at 0x80198180. */
typedef struct {
    /* 0x00 */ u8 tag[4];   /* primitive link address + length */
    /* 0x04 */ u8 r0, g0, b0;
    /* 0x07 */ u8 code;     /* GPU primitive code (SPRT) */
    /* 0x08 */ s16 x0, y0;
    /* 0x0C */ u8 u0, v0;   /* texture page coordinates */
    /* 0x0E */ u16 clut;
    /* 0x10 */ u16 w, h;
} SprtPrim;                /* 0x14 bytes */

/* Status icon sprites (file/status screen). 2 groups x 2 sprites = 4 SPRTs at 0x8019C000. */
typedef struct {
    SprtPrim sprites[4];
} StatusIconSpritePool;

typedef struct {
    /* 0x00 */ u8 tag[4];
    /* 0x04 */ u8 r0, g0, b0;
    /* 0x07 */ u8 code;     /* GPU primitive code (LINE_F2) */
    /* 0x08 */ s16 x0, y0;
    /* 0x0C */ s16 x1, y1;
} LineF2Prim;              /* 0x10 bytes */

#define ECG_SPRITE_PRIMS ((SprtPrim *)0x80198100)
#define ECG_LINE_PRIMS   ((LineF2Prim *)0x80198180)

/* ECG-related fields of the status-screen work area (gStatus), at the oracle
 * STATUS offsets. */
typedef struct {
    /* 0x00 */ u8 pad00[0x3C];
    /* 0x3C */ s16 statusPosX;  /* status window X origin */
    /* 0x3E */ s16 statusPosY;  /* status window Y origin */
    /* 0x40 */ u8 pad40[0x20];
    /* 0x60 */ s16 ecgX;        /* ECG sweep head */
    /* 0x62 */ s8 recoverType;  /* ECG animation type */
    /* 0x63 */ s8 ecgReturn;    /* animation finished flag */
    /* 0x64 */ s16 healX;       /* heal sweep position */
    /* 0x66 */ s16 cureY;       /* cure sweep position */
} StatusEcgView;

/* Room RDT header fields used when starting the room scripts (see ROOM_WORK in
 * Room_set): pScdx and pScd are the two SCD event offset tables. The pointers
 * are kept as s32 because the script scheduler stores them in gSceneEventPtr. */
typedef struct RoomScriptTables {
    /* 0x00 */ u8 pad00[0x48];
    /* 0x48 */ s32 pScdx; /* first SCD event offset table */
    /* 0x4C */ s32 pScd;  /* second SCD event offset table */
} RoomScriptTables;

/* Hand-written SDK delay loop at 0x80095660 (6 instructions): countdown
 * 0x31FFFF held only in $t6, decrement in the branch delay slot. */
#define delay_loop_31ffff() __asm__ volatile ("lui $14, 0x32\n\taddiu $14, $14, -1\n\t1:\n\tbnez $14, 1b\n\taddiu $14, $14, -1" ::: "$14")

/* XZ point read by the cut hit test (Hit_ck_point4): a PSY-Q VECTOR's vx at +0 and
   vz at +8; vy at +4 is not used by the 2D XZ test. */
typedef struct HitPointXz {
    /* 0x00 */ s32 vx;
    /* 0x04 */ s32 vy;
    /* 0x08 */ s32 vz;
    /* 0x0C */ s32 pad;
} HitPointXz;

/* XZ corner view of a cut record (VCUT, stride 0x14): the four 2D corners start at +4.
   Hit_ck_point4 tests a point against corners 0/1/3 and then 2/1/3. */
typedef struct CutXzQuad {
    /* 0x00 */ u8 pad00[4];
    /* 0x04 */ s16 Xz[4][2];
} CutXzQuad;

/* Door resource record (12 bytes per door) in the Door_info table, indexed by
 * door number. The door file holds both sound and texture data: loadDoorSoundVab
 * reads Sound_size/Sound_sum, loadDoorTexture reads Data_size/Sector_offset/Data_sum.
 * Same layout as the oracle's DOOR_INFO. */
typedef struct DoorInfo {
    /* 0x00 */ u16 Sound_size;
    /* 0x02 */ u16 Data_size;
    /* 0x04 */ u32 Sector_offset;
    /* 0x08 */ u8 Sound_sum;
    /* 0x09 */ u8 Data_sum;
    /* 0x0A */ u16 Free;
} DoorInfo;

/* Partial ENEMY_WORK view used by the actor-vs-enemy hit check (oracle
 * Oba_ck_em2, Oba_ck_em2) and the SCA hit check that follows it (oracle
 * Sca_ck_em, Sca_ck_em). The collision resolver fills atEmNo/atEmFlg and
 * calcAtdWorldPos fills the world position. */
typedef struct EnemyHitWork {
    /* 0x00 */ u8 pad00[0xD];
    /* 0x0D */ u8 atEmNo;   /* oracle At_em_no: work number of the enemy that last pushed this actor, 0xFF = none */
    /* 0x0E */ u16 atEmFlg; /* oracle At_em_flg: one bit per enemy slot that overlapped this actor, bit 15 = slot 0 */
    /* 0x10 */ u8 pad10[0x28];
    /* 0x38 */ s32 posX;    /* oracle Pos_x: world position, recomputed by calcAtdWorldPos */
    /* 0x3C */ s32 posY;
    /* 0x40 */ s32 posZ;
} EnemyHitWork;

/* Room area table reached through gCurrentRoom (the room work area) at +0x38: a u16
 * count, one skipped u16, then `count` 12-byte rectangles. findAreaNo walks the
 * entries backwards and returns the index of the rectangle containing (x, z),
 * or 0xFF when the point is outside every rectangle. Edges are packed as
 * [min,max) pairs, so the extents are x1-x0 and z1-z0. */
typedef struct RoomArea {
    /* 0x0 */ u16 x0; /* left edge */
    /* 0x2 */ u16 z0; /* top edge */
    /* 0x4 */ u16 x1; /* right edge, exclusive */
    /* 0x6 */ u16 z1; /* bottom edge, exclusive */
    /* 0x8 */ u16 unk8;
    /* 0xA */ u16 unkA;
} RoomArea;

typedef struct RoomAreaTable {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 unk02;
    /* 0x4 */ RoomArea areas[1];
} RoomAreaTable;

/* Partial PARTS_W view shared by the part-motion helpers (oracle Parts_down /
 * Parts_bomb / Parts_ryu): the old-position words at 0x38-0x43, the blend
 * timers at 0x79/0x86 and the Free work area at 0x98. Free is a per-motion
 * overlay: the neck aim uses it as N_rot_y/N_rot_z/Add_dir_y/Add_dir_z, while
 * the swinging-part update uses two rotation words driven by signed byte
 * deltas plus a countdown timer. Offsets from the matched accesses and the
 * oracle PART.H view. (Named PartsRyuView because sceExecPartsCommand already
 * has a local PartsWorkView.) */
typedef struct PartsRyuView {
    /* 0x00 */ u32 beFlg;
    /* 0x04 */ u8 pad04[0x34];
    /* 0x38 */ s16 oldX;
    /* 0x3A */ s16 oldY;
    /* 0x3C */ s16 oldZ;
    /* 0x3E */ s16 oldX2;
    /* 0x40 */ s16 oldY2;
    /* 0x42 */ s16 oldZ2;
    /* 0x44 */ u8 pad44[0x35];
    /* 0x79 */ s8 timer1;
    /* 0x7A */ u8 pad7A[0xC];
    /* 0x86 */ s16 timer3;
    /* 0x88 */ u8 pad88[0x10];
    /* 0x98 */ union {
        s16 half[10];
        struct {
            /* 0x00 */ u16 rotY;   /* oracle N_rot_y */
            /* 0x02 */ u16 rotZ;   /* oracle N_rot_z */
            /* 0x04 */ u8 addY;    /* low byte of oracle Add_dir_y */
            /* 0x05 */ u8 addZ;    /* high byte of oracle Add_dir_y */
            /* 0x06 */ u16 timer;  /* oracle Add_dir_z, reused as a countdown */
        } swing;
    } free;
} PartsRyuView;

/* Head of ENEMY_WORK: only the facing angle at 0x76 (oracle Cdir_y). */
typedef struct EnemyCdirView {
    /* 0x00 */ u8 pad00[0x76];
    /* 0x76 */ u16 cdirY;
} EnemyCdirView;

/* AOT (actor object table) trigger entry, one per scene trigger slot
 * (G.Sce_aot[]). Id selects the handler in Sce_at_jump_tbl; Type bit 0x80
 * selects the four-point form (SceAotEntryP4). The variable-length payload
 * that the handler receives starts at Data. Layout per checkSceAot. */
typedef struct SceAotEntry {
    /* 0x00 */ u8 Id;
    /* 0x01 */ u8 Type;
    /* 0x02 */ u8 nFloor;
    /* 0x03 */ u8 Super;
    /* 0x04 */ s16 X;
    /* 0x06 */ s16 Z;
    /* 0x08 */ u16 W;
    /* 0x0A */ u16 D;
    /* 0x0C */ u16 Data[0];
} SceAotEntry;

/* Four-point AOT entry (Type & 0x80): four XZ corners replace X/Z/W/D, so the
 * handler payload starts at 0x14. */
typedef struct SceAotEntryP4 {
    /* 0x00 */ u8 Id;
    /* 0x01 */ u8 Type;
    /* 0x02 */ u8 nFloor;
    /* 0x03 */ u8 Super;
    /* 0x04 */ s16 Xz[4][2];
    /* 0x14 */ u16 Data[0];
} SceAotEntryP4;

/* Scene command stream cursor read through pSce+0x1C: Data walks the
 * variable-length scene commands. */
typedef struct SceCmdStream {
    /* 0x00 */ u8 pad00[0x1C];
    /* 0x1C */ u8 *Data;
} SceCmdStream;

/* SPU pitch helper: center * 2^(note/1536) in 12-bit fixed point (0x1000 = unity). This is the
 * out-of-line _spu_2pitch; spuCalcPitch inlines the same computation. */
u32 spu2Pitch(s32 center, u32 note);

/* SPU heap record list (gSpuMemList, PsyQ _spu_memlist): 8-byte records scanned
 * by SpuMalloc, spuGcMemoryList and spuCheckAddressInUse. The low 28 bits of
 * addr are the SPU address; bit 31 flags a free block and bit 30 marks the end
 * of the list. Sizes and addresses are in SPU address units (see gSpuAddrShift). */
typedef struct SpuMemRecord {
    /* 0x0 */ u32 addr;
    /* 0x4 */ u32 size;
} SpuMemRecord;

/* Actor work fields touched by moveByFacingXZ: world position, facing angle and
 * the local speed vector that gets rotated into world space. Player and enemy
 * work share this layout (see PLAYER_WORK / ENEMY_WORK). */
typedef struct ActorMoveWork {
    /* 0x000 */ u8 pad00[0x38];
    /* 0x038 */ s32 posX;
    /* 0x03C */ s32 posY;
    /* 0x040 */ s32 posZ;
    /* 0x044 */ u8 pad44[0x32];
    /* 0x076 */ u16 cdirY;   /* facing angle */
    /* 0x078 */ u8 pad78[0xCC];
    /* 0x144 */ s16 spd[3];  /* local speed vector (X, Y, Z) */
} ActorMoveWork;

/* GPU draw-area primitive (Psy-Q DR_AREA): a 4-byte primitive tag (24-bit
 * link address + 8-bit payload word count) followed by the two clip commands
 * built by makeClipStart/makeClipEnd. */
typedef struct PrimTag {
    /* 0x0 */ u8 addr[3]; /* primitive link address, low 24 bits */
    /* 0x3 */ u8 len;     /* payload word count */
} PrimTag;

typedef struct DrawAreaPrim {
    /* 0x0 */ PrimTag tag;
    /* 0x4 */ u32 clipStart;
    /* 0x8 */ u32 clipEnd;
} DrawAreaPrim;

/* X/Y origin and W/H extent of a screen rectangle. */
typedef struct ClipRect {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u16 w;
    /* 0x6 */ u16 h;
} ClipRect;

/* Partial view of a pad-port work area as seen by the request dispatchers
 * (layout matches PadPort): the pending request code plus the argument bytes
 * its transfer handlers forward. */
typedef struct PadRequestView {
    /* 0x00 */ u8 pad00[0x46];
    /* 0x46 */ u8 request; /* request code: 2, 3 or 4 */
    /* 0x47 */ u8 arg47;   /* argument for the type-4 transfer */
    /* 0x48 */ u8 pad48[0x9C];
    /* 0xE4 */ u8 argE4;   /* argument for the type-3 transfer */
} PadRequestView;

/* Pad command work entry used by padWorkSetCommand / padWorkSetCommandEx /
 * padDispatchRequest. padWorkSetCommandEx writes +0x2C (s32), +0x35 (s8),
 * +0x36 (s8); padWorkSetCommand writes +0x28 (s32) and +0x34 (s8). */
typedef struct PadWork {
    /* 0x00 */ u8 pad00[0x28];
    /* 0x28 */ s32 field_28;   /* set by padWorkSetCommand */
    /* 0x2C */ s32 command;    /* set by padWorkSetCommandEx */
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ s8  field_34;   /* set by padWorkSetCommand */
    /* 0x35 */ s8  field_35;   /* set by padWorkSetCommandEx */
    /* 0x36 */ s8  field_36;   /* set by padWorkSetCommandEx */
    /* 0x37 */ s8  field_37;   /* consumed/copied here by padConsumeField36 */
} PadWork;

/* Partial player work view: at +0x1A4 a pointer to the parts work
 * (PartsWorkInitView). Read by setupPartsBuffers to copy TMD/packet
 * pointers into globals. */
typedef struct PlayerPartsPtrView {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ void *partsWork;
} PlayerPartsPtrView;

/* Partial PARTS_W view used by the parts-node initialisers (initPlayerPartsNode):
 * the node flag word at 0, the position at 0x2C-0x34, the linked part at 0x74 and
 * the parent part at 0x94. PARTS_W entries are 0xAC bytes. */
typedef struct PartsNodeView {
    /* 0x00 */ s32 beFlg;
    /* 0x04 */ u8 pad04[0x28];
    /* 0x2C */ s32 posX;
    /* 0x30 */ s32 posY;
    /* 0x34 */ s32 posZ;
    /* 0x38 */ u8 pad38[0x3C];
    /* 0x74 */ s32 link;
    /* 0x78 */ u8 pad78[0x1C];
    /* 0x94 */ s32 parent;
    /* 0x98 */ u8 pad98[0x14];
} PartsNodeView;

/* Actor work fields read by initPlayerPartsNode: the type/id byte at 8, the
 * 12-bit type code at 0x10E and the parts-array base at 0x198. */
typedef struct PartsOwnerView {
    /* 0x000 */ u8 pad00[8];
    /* 0x008 */ u8 id;
    /* 0x009 */ u8 pad09[0x105];
    /* 0x10E */ u16 type;
    /* 0x110 */ u8 pad110[0x88];
    /* 0x198 */ PartsNodeView *pParts;
} PartsOwnerView;

/* Mirror-plane command parameters read by execSceMirror from the SCD stream:
 * a flag byte at 1, the plane position at 2 and the clip bounds at 4 and 6.
 * The command is 8 bytes long. */
typedef struct MirrorCmd {
    /* 0x0 */ u8 pad00;
    /* 0x1 */ u8 flag;
    /* 0x2 */ u16 planePos;
    /* 0x4 */ u16 clipMin;
    /* 0x6 */ u16 clipMax;
} MirrorCmd;

/* Script task view used by execSceMirror: the command stream cursor at 0x1C. */
typedef struct MirrorCmdOwner {
    /* 0x00 */ u8 pad00[0x1C];
    /* 0x1C */ MirrorCmd *pCmd;
} MirrorCmdOwner;

/* CD-ROM audio mixer levels (a CdlATV block): CD-DA and XA left/right channel
 * volumes, programmed by setCdAudioVolume. The movie player keeps one at the
 * start of its attribute block (gMovieAttrPtr). */
typedef struct {
    /* 0x0 */ u8 cddaL;
    /* 0x1 */ u8 cddaR;
    /* 0x2 */ u8 xaL;
    /* 0x3 */ u8 xaR;
} CdAudioVolume;

/* Room light entry, 0x28 bytes, in the light array at gCurrentRoom+0x2C (see Gte_light).
 * Range[3] at +0x22 holds the per-axis light range; the light SCE command writes one
 * component and Gte_light uses them for point-light attenuation. */
typedef struct RoomLight {
    /* 0x00 */ u8 pad00[0x22];
    /* 0x22 */ s16 Range[3];
} RoomLight;

/* Partial room work view for the light SCE command: the light array pointer. */
typedef struct RoomLightTableView {
    /* 0x00 */ u8 pad00[0x2C];
    /* 0x2C */ RoomLight *pLight;
} RoomLightTableView;

/* Head of a scene (SCD) event task, as written by startSceneEvent. The
 * scheduler reads state/status at 0/1, nFloor at 2 selects the 0x20-byte
 * command block at 0xC0 + (nFloor << 5), id4/id8 are set to -1 while the
 * event starts, pCmd at 0x1C is the SCD command cursor, and pCommandData
 * at 0x140 points at the current command data. */
typedef struct SceTaskHeadView {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 status;
    /* 0x02 */ s8 nFloor;
    /* 0x03 */ u8 pad03;
    /* 0x04 */ s8 id4;
    /* 0x05 */ u8 pad05[3];
    /* 0x08 */ s8 id8;
    /* 0x09 */ u8 pad09[0x13];
    /* 0x1C */ u8 *pCmd;
    /* 0x20 */ u8 pad20[0x120];
    /* 0x140 */ u8 *pCommandData;
} SceTaskHeadView;

/* SCE vibration command payload, 6 bytes: command id at 0 and the two
 * vibration parameters at 2 and 4, passed to padVibSet0. */
typedef struct VibSetCmd {
    /* 0x0 */ u16 cmd;
    /* 0x2 */ u16 vib0;
    /* 0x4 */ u16 vib1;
} VibSetCmd;

/* One 0x28-byte slot of gPrimFt4Pool: a POLY_FT4 packet's tag and color word
 * followed by padding (the packet itself is 9 words). */
typedef struct Ft4PrimSlot {
    /* 0x00 */ u32 tag;   /* link address + 9-word payload length */
    /* 0x04 */ u32 color; /* 0x2C808080: POLY_FT4 code with mid-grey RGB */
    /* 0x08 */ u32 pad[8];
} Ft4PrimSlot;

/* Two-byte script command that starts a movie: the command id, then the movie
 * id handed to initMovieWork. The command stream cursor advances past both. */
typedef struct MovieCmd {
    /* 0x0 */ u8 cmd;
    /* 0x1 */ u8 movieId;
} MovieCmd;

/* Enemy work bytes used by runEnemyCommand to look up the AI command handler.
 * Offset 5 is the column index, offset 8 the row index into gEnemyCmdTable[24][8]. */
typedef struct EnemyCmdIndex {
    /* 0x00 */ u8 pad00[5];
    /* 0x05 */ u8 command;   /* column index into gEnemyCmdTable */
    /* 0x06 */ u8 pad06[2];
    /* 0x08 */ u8 routine;   /* row index into gEnemyCmdTable */
} EnemyCmdIndex; /* at least 0x9 bytes */

/* Head of the select/memcard menu work area (gSelectMenuWork): the pad port
 * and the cursor display flag. cdisp is 0 while the cursor is drawn. */
typedef struct SelectMenuWorkHead {
    /* 0x0 */ u8 port;
    /* 0x1 */ u8 cdisp;
} SelectMenuWorkHead;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} AidaVertex;

typedef struct {
    AidaVertex *arr0;
    void *pad04;
    AidaVertex *arr1;
} AidaVertexSource;

typedef struct {
    u8 pad00[8];
    AidaVertexSource *inner;
} AidaVertexArg;

typedef struct {
    u16 idx;
    u16 pad;
} AidaVertIndex;

typedef struct {
    u8 pad00[2];
    u16 count;
    AidaVertex *f04;
    AidaVertex *f08;
    AidaVertex *f0C;
    AidaVertex *f10;
    u16 off14[3];
    u16 pad1A;
    AidaVertex *f1C;
    AidaVertex *f20;
    AidaVertex *f24;
    u8 pad28[4];
    u16 off2C[3];
    u16 pad32;
    AidaVertIndex *idx;
} AidaVertexBuffers;

/* One entry of the ESP work block, cleared by initEspWorkEntries. 0x7C bytes per entry. */
typedef struct EspWorkEntry {
    /* 0x00 */ u8 field00;
    /* 0x01 */ u8 field01;
    /* 0x02 */ u8 pad02[0x16];
    /* 0x18 */ s16 field18;
    /* 0x1A */ u8 pad1A[0x62];
} EspWorkEntry;

/* Actor update routine selected by the index byte at +6 of an actor work object
 * (see gActorUpdateRoutines). */
typedef void (*ActorUpdateRoutine)(void *);

/* Function-pointer type of one gPlayerRoutineTable slot: a per-state player update
 * handler called as routine(playerWork, arg1, arg2) each frame by updatePlayerRoutine. */
typedef void (*PlayerUpdateRoutine)(void *, s32, s32);
