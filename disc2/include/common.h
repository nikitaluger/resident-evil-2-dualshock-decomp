/* context.h for Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2): shared by every function. Agents grow it with edit_context:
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

/* End of the bump-allocated heap region used by memAlloc. */
#define MEM_HEAP_END 0x801FED00U

/* Sequence track channel work block (0xB0 bytes per channel).  Field 0x00 is the
 * event-stream read cursor; 0x26 holds the last event byte read; 0x90 holds the
 * pending delta time in ticks. */
typedef struct SeqChannelWork {
    u8 *eventCursor;   /* 0x00: next event byte to read */
    u8 pad01[0x26 - 4];
    u8 lastEvent;      /* 0x26: most recent event byte */
    u8 pad02[0x90 - 0x27];
    s32 deltaTime;     /* 0x90: pending delta ticks */
} SeqChannelWork;

/* Volume block handed to writeSpuVolumeRegisters: flags pick which channel(s)
 * to write (bit 1 = left, bit 2 = right, 0 = both), then the two 16-bit volumes. */
typedef struct SpuVolBlock {
    s32 flags;      /* 0x00: bit 1 = update left, bit 2 = update right, 0 = update both */
    u8 pad04[4];    /* 0x04 */
    u16 volLeft;    /* 0x08 */
    u16 volRight;   /* 0x0A */
} SpuVolBlock;

/* PSX break instruction (MAIN.C trap(code)). */
#define trap(code) __asm__ volatile ("break %0" : : "i"(code))

/* Diedemo/PSY-Q: store SXSY from $14 after prelude gte_rtps(). */
#define gte_stsxy2(p) __asm__ volatile ("swc2 $14, 0(%0)" :: "r" (p))

/* GTE helper macros ported from Disc 1 context for shared enemy/part rendering code. */
#define gte_ldlv0_c(p) __asm__ volatile ("lhu $t5, 4(%0)\n\tlhu $t4, 0(%0)\n\tsll $t5, $t5, 16\n\tor $t4, $t4, $t5\n\tmtc2 $t4, $0\n\tlwc2 $1, 8(%0)\n\tnop\n\tnop\n\tcop2 0x0480012" :: "r" (p) : "$12", "$13")
#define gte_SetLightMatrix_c(m) __asm__ volatile ("lw $t4, 0(%0)\n\tlw $t5, 4(%0)\n\tctc2 $t4, $8\n\tctc2 $t5, $9\n\tlw $t4, 8(%0)\n\tlw $t5, 12(%0)\n\tlw $t6, 16(%0)\n\tctc2 $t4, $10\n\tctc2 $t5, $11\n\tctc2 $t6, $12" : : "r" (m) : "$12", "$13", "$14")
#define gte_SetBackColor(r, g, b) __asm__ volatile ("sll $12, %0, 4\n\tsll $13, %1, 4\n\tsll $14, %2, 4\n\tctc2 $12, $13\n\tctc2 $13, $14\n\tctc2 $14, $15" :: "r" (r), "r" (g), "r" (b) : "$12", "$13", "$14")
#define gte_SetColorMatrix_c(m) __asm__ volatile ("lw $12, 0(%0)\n\tlw $13, 4(%0)\n\tctc2 $12, $16\n\tctc2 $13, $17\n\tlw $12, 8(%0)\n\tlw $13, 12(%0)\n\tlw $14, 16(%0)\n\tctc2 $12, $18\n\tctc2 $13, $19\n\tctc2 $14, $20" :: "r" (m) : "$12", "$13", "$14")
#define gte_SetRotTransMatrix(m) do { gte_SetRotMatrix(m); gte_SetTransMatrix(m); } while (0)

/* Psy-Q libgte wrapper macros ported from Disc 1 context. */
#define gte_SetTransMatrix_lib(p) __asm__ volatile ("lw $t0, 0x14(%0)\n\tlw $t1, 0x18(%0)\n\tlw $t2, 0x1C(%0)\n\tctc2 $t0, $5\n\tctc2 $t1, $6\n\tctc2 $t2, $7" :: "r" (p) : "$8", "$9", "$10")
#define gte_SetRotMatrix_lib(p) __asm__ volatile ("lw $t0, 0(%0)\n\tlw $t1, 4(%0)\n\tlw $t2, 8(%0)\n\tlw $t3, 12(%0)\n\tlw $t4, 16(%0)\n\tctc2 $t0, $0\n\tctc2 $t1, $1\n\tctc2 $t2, $2\n\tctc2 $t3, $3\n\tctc2 $t4, $4\n\t" :: "r" (p) : "$8", "$9", "$10", "$11", "$12")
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

/* StopRCnt helper: indexed gIntrMaskTable load through $v0 (Disc 1 stack_95968_mask shifted to Disc 2). */
#define stack_95968_mask(v, p, idx) ({ register s32 *_p asm("$5"); register s32 _i asm("$4"); register s32 _t asm("$3"); _p = (p); _i = (idx); __asm__ volatile ("lui $2, %%hi(gIntrMaskTable)\n\taddu $2, $2, $4\n\tlw $2, %%lo(gIntrMaskTable)($2)\n\tlw $3, 4($5)\n\tnor $2, $0, $2\n\tand $3, $3, $2" : "=r" (_t) : "r" (_p), "r" (_i) : "$2", "memory"); (v) = _t; })

/* SPAD stack trampoline bodies (Disc 2 shifted symbols gSysFlag / gSavedMainSp / D_800CE50C). */
#define spad_set_stack2_body() __asm__ volatile ("lui $a0, 0xEFFF\n\tlui $v1, %%hi(gSysFlag)\n\taddiu $v1, $v1, %%lo(gSysFlag)\n\tori $a0, $a0, 0xFFFF\n\tlw $v0, 0($v1)\n\tlui $a1, %%hi(D_800CE50C)\n\taddiu $a1, $a1, %%lo(D_800CE50C)\n\tand $v0, $v0, $a0\n\tsw $v0, 0($v1)\n\taddu $t0, $a1, $zero\n\tsw $sp, 0($t0)\n\tlui $a1, %%hi(gSavedMainSp)\n\taddiu $a1, $a1, %%lo(gSavedMainSp)\n\taddu $t0, $a1, $zero\n\tlw $sp, 0($t0)" : : : "$3", "$4", "$2", "$5", "$8", "memory")
#define spad_reset_stack2_body() __asm__ volatile ("lui $v0, %%hi(gSysFlag)\n\taddiu $v0, $v0, %%lo(gSysFlag)\n\tlui $a0, 0x1000\n\tlw $v1, 0($v0)\n\tlui $a1, %%hi(D_800CE50C)\n\taddiu $a1, $a1, %%lo(D_800CE50C)\n\tor $v1, $v1, $a0\n\tsw $v1, 0($v0)\n\taddu $t0, $a1, $zero\n\tlw $sp, 0($t0)" : : : "$2", "$3", "$4", "$5", "$8", "memory")
#define spad_reset_stack_body() __asm__ volatile ("lui $a0, 0xEFFF\n\tlui $v1, %%hi(gSysFlag)\n\taddiu $v1, $v1, %%lo(gSysFlag)\n\tori $a0, $a0, 0xFFFF\n\tlw $v0, 0($v1)\n\tlui $a1, %%hi(gSavedMainSp)\n\tlw $a1, %%lo(gSavedMainSp)($a1)\n\tand $v0, $v0, $a0\n\tsw $v0, 0($v1)\n\taddu $sp, $a1, $zero" : : : "$3", "$4", "$2", "$5", "memory")
#define spad_set_stack_body() __asm__ volatile ("lui $v0, %%hi(gSysFlag)\n\taddiu $v0, $v0, %%lo(gSysFlag)\n\tlui $a0, 0x1000\n\tlw $v1, 0($v0)\n\tlui $a1, %%hi(gSavedMainSp)\n\taddiu $a1, $a1, %%lo(gSavedMainSp)\n\tor $v1, $v1, $a0\n\tsw $v1, 0($v0)\n\taddu $t0, $a1, $zero\n\tsw $sp, 0($t0)\n\tlui $a1, 0x1F80\n\tori $a1, $a1, 0x03FC\n\taddu $sp, $a1, $zero" : : : "$2", "$3", "$4", "$5", "$8", "memory")

/* GTE helpers for sortBombPartsGt3/Gt4 and sortTmdGt3/Gt4Ground (ported from Disc 1). */
#define gte_ldlv0_load(p) __asm__ volatile ("lhu $t5, 4(%0)\n\tlhu $t4, 0(%0)\n\tsll $t5, $t5, 16\n\tor $t4, $t4, $t5\n\tmtc2 $t4, $0\n\tlwc2 $1, 8(%0)" :: "r" (p) : "$12", "$13")
#define gte_ReadRotMatrix_c(m) __asm__ volatile ("cfc2 $t4, $0\n\tcfc2 $t5, $1\n\tsw $t4, 0(%0)\n\tsw $t5, 4(%0)\n\tcfc2 $t4, $2\n\tcfc2 $t5, $3\n\tcfc2 $t6, $4\n\tsw $t4, 8(%0)\n\tsw $t5, 12(%0)\n\tsw $t6, 16(%0)\n\tcfc2 $t4, $5\n\tcfc2 $t5, $6\n\tcfc2 $t6, $7\n\tsw $t4, 20(%0)\n\tsw $t5, 24(%0)\n\tsw $t6, 28(%0)" :: "r" (m) : "$12", "$13", "$14", "memory")

/* Shared helpers ported from Disc 1 context for TaskSleep / Sce_Save. */
#define task_store_ra(p) __asm__ volatile ("addu $8, %0, $0\n\tsw $31, 0($8)" :: "r" (p) : "$8", "memory")
#define gte_decl_u16_a0(p) register u16 p asm("$4")
#define gte_decl_ptr_v1(type, p) register type *p asm("$3")
#define gte_decl_oldv_v1(p) register s32 p asm("$3")

/* GTE read-back store helpers used by SortGT3_lno (sortGT3). */
#define gte_stflg_m(p) __asm__ volatile ("swc2 $24, %0" :: "m" (*(p)) : "memory")
#define gte_stotz_m(p) __asm__ volatile ("swc2 $7, %0" :: "m" (*(p)) : "memory")

/* Shared GTE helpers ported from Disc 1 context for remaining game rendering functions. */
#define gte_ldsvc(p) __asm__ volatile ("lhu $t4, 0(%0)\n\tlhu $t5, 6(%0)\n\tlhu $t6, 12(%0)\n\tmtc2 $t4, $9\n\tmtc2 $t5, $10\n\tmtc2 $t6, $11" :: "r" (p) : "$12", "$13", "$14")
#define gte_stsvc(p) __asm__ volatile ("mfc2 $t4, $9\n\tmfc2 $t5, $10\n\tmfc2 $t6, $11\n\tsh $t4, 0(%0)\n\tsh $t5, 6(%0)\n\tsh $t6, 12(%0)" :: "r" (p) : "$12", "$13", "$14")
#define gte_stsxy3_eff(p) __asm__ volatile ("swc2 $12, 8(%0)\n\tswc2 $13, 20(%0)\n\tswc2 $14, 32(%0)" :: "r" (p))
#define gte_nop() __asm__ volatile ("nop")
#define gte_decl_szv_v0(p) register s32 p asm("$2")

/* Collision actor work types shared by SCA rectangle collision routines (from Disc 1 context). */
typedef struct ScaCollisionWork {
    u8 pad0[0x84];
    s32 unk_84;
    u8 pad88[0x4];
    s32 unk_8C;
    u16 unk_90;
    u16 unk_92;
    u8 pad94[0x84];
    s16 unk_118;
    s16 unk_11A;
} ScaCollisionWork;
typedef ScaCollisionWork S_func_8004C858_arg0;
typedef struct ScaRect {
    s16 unk_00;
    s16 unk_02;
    u16 unk_04;
    u16 unk_06;
} ScaRect;
typedef ScaRect S_func_8004C858_arg2;

/* Circle obstacle for the SCA push-out routines: the bounding square's near
 * corner plus its diameter (centre = x + w/2, z + d/2). */
typedef struct ScaCircle {
    s16 x;   /* 0x00: near-corner X */
    s16 z;   /* 0x02: near-corner Z */
    u16 w;   /* 0x04: diameter along X */
    u16 d;   /* 0x06: diameter along Z */
} ScaCircle;

/* The SCA hit result g_scaHitResult (0x800C3B30) carries a ScaCircle at +0xC that the
 * capsule checks fill in before calling the circle test.  Its four fields are addressed as
 * separate symbols (g_scaHitCircleZ/W/D, with X reached as g_scaHitCircleD - 6) so that each
 * access stays $gp-relative small data, as the original object layout had it. */

/* SCA collision rectangle (the record gScaHitData points at).  It is an
 * axis-aligned floor area: x/z are the near corner, w/d the extents.  The
 * type word packs the ledge orientation in bits 4-5 and the floor's height
 * above the level base in the upper bits; floors is a bitmask of the floor
 * levels that overlap the rectangle (lowest set bit = base level). */
typedef struct ScaArea {
    s16 x;        /* 0x00: near-corner X */
    s16 z;        /* 0x02: near-corner Z */
    u16 w;        /* 0x04: width along X */
    u16 d;        /* 0x06: depth along Z */
    u16 pad08;    /* 0x08 */
    u16 type;     /* 0x0A: bit 4 = side, bit 5 = Z-aligned, bits 6-10 = level, bits 11+ = height */
    s32 floors;   /* 0x0C: floor-level bitmask */
} ScaArea;

/* Signed rectangle (Psy-Q RECT) for drawing destinations and clip boxes. */
typedef struct RectS16 {
    s16 x, y, w, h;
} RectS16;

/* GPU DMA packet (Psy-Q DR_ENV): a linked-list tag followed by GP0 command words. */
typedef struct GpuPacket {
    u32 tag;        /* next-command address (low 24 bits) | word count (high 8 bits) */
    u32 code[15];   /* GP0 command words */
} GpuPacket;

#define empty_barrier() __asm__ volatile ("")

/* Psy-Q GTE register-pinned helper macros ported from Disc 1 context. */
#define gte_getflg_t0(v) ({ register s32 _t asm("$8"); __asm__ volatile ("cfc2 %0, $31" : "=r" (_t)); (v) = _t; })
#define gte_getflg_v1(v) ({ register s32 _t asm("$3"); __asm__ volatile ("cfc2 %0, $31" : "=r" (_t)); (v) = _t; })
#define gte_getotz(v) __asm__ volatile ("mfc2 %0, $7" : "=r" (v))
#define gte_getsz0(v) __asm__ volatile ("mfc2 %0, $19" : "=r" (v))
#define gte_ldarg_t0(p, a) ({ register void *_t asm("$8"); _t = (a); (p) = _t; })
#define gte_ldarg_t1(p, a) ({ register void *_t asm("$9"); _t = (a); (p) = _t; })
#define gte_ldarg_t2(p, a) ({ register s32 *_t asm("$10"); _t = (s32 *) (a); (p) = _t; })
#define gte_ldarg_t3(v, a) ({ register s32 _t asm("$11"); _t = (a); (v) = _t; })
#define gte_move_v0_a2(v, r) ({ register void *_t asm("$2"); register void *_s asm("$6"); _s = (r); __asm__ volatile ("addu $v0, $a2, $zero" : "=r" (_t) : "r" (_s)); (v) = _t; })
#define gte_stlvnl_a1(r) ({ register s32 *_t asm("$5"); _t = (r); __asm__ volatile ("swc2 $25, 0(%0)\n\tswc2 $26, 4(%0)\n\tswc2 $27, 8(%0)" : "=r" (_t) : "0" (_t)); (r) = _t; })
#define gte_stsv_a2(r) ({ register void *_t asm("$6"); _t = (r); __asm__ volatile ("mfc2 $t0, $9\n\tmfc2 $t1, $10\n\tmfc2 $t2, $11\n\tsh $t0, 0(%0)\n\tsh $t1, 2(%0)\n\tsh $t2, 4(%0)" : "=r" (_t) : "0" (_t) : "$8", "$9", "$10"); (r) = _t; })
#define gte_trans_decl_a1(type, p) register type *p asm("$5")
#define gte_trans_decl_t1(p) register s32 p asm("$9")
#define gte_trans_decl_t2(p) register s32 p asm("$10")
#define gte_trans_decl_t3(p) register s32 p asm("$11")
#define gte_trans_decl_v0(type, p) register type *p asm("$2")
#define gte_trans_move_v0_a1(v, r) ({ register void *_t asm("$2"); register void *_s asm("$5"); _s = (r); __asm__ volatile ("addu $v0, $a1, $zero" : "=r" (_t) : "r" (_s) : "memory"); (v) = _t; })

#define gte_decl_u32_t0(p) register u32 p asm("$8")

#define pad97494_decl_s3(p) register s32 p asm("$19")
#define pad97494_decl_v1(p) register s32 p asm("$3")

/* Pinned register/helper macros ported from Disc 1 context. */
#define reg_use_7a(x) __asm__ volatile ("" :: "r"((x)))
#define eval930_f54v() register u16 f54v asm("$2")
#define eval930_f58v() register u16 f58v asm("$3")
#define eval930_temp() register s32 temp_v0 asm("$6")
#define eval930_upd_local() register s32 u1 asm("$2")
#define gva_decl_ctr(p) register u16 p asm("$5")
#define gva_decl_va1(p) register s16 p asm("$6")
#define gva_decl_voll(p) register u16 p asm("$5")

#define pin_t6(x) register s32 x asm("$14")

#define pin_ptr_t6(x) register void *x asm("$14")

#define delay_loop_31ffff() __asm__ volatile ("lui $14, 0x32\n\taddiu $14, $14, -1\n\t1:\n\tbnez $14, 1b\n\taddiu $14, $14, -1" ::: "$14")

#define ATTR_NORETURN __attribute__((noreturn))
#define body_8009828C() __asm__ volatile ("lui $2, 0x800a\n\taddiu $2, $2, -0x7d40\n\tlui $1, 0x800c\n\tsw $2, 0x3970($1)\n\tlui $2, 0x800a\n\taddiu $2, $2, -0x792c\n\tlui $1, 0x800c\n\tsw $2, 0x3974($1)\n\tlui $2, 0x800a\n\taddiu $2, $2, -0x7c6c\n\tlui $1, 0x800c\n\tjr $31\n\tsw $2, 0x3978($1)" ::: "$1", "$2")

#define rte_rot_y_rows(p, c, s) __asm__ volatile ("lh $t2, 6(%0)\n\tlh $t5, 12(%0)\n\tmultu $t0, $t2\n\tlh $t3, 8(%0)\n\tlh $t6, 14(%0)\n\tmflo $t8\n\tlh $t4, 10(%0)\n\tlh $t7, 16(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 6(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 8(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 10(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 12(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 14(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 16(%0)" :: "r" (p), "r" (c), "r" (s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory")
#define rte_rot_y_head4(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\t9: bgez $t7, 1f\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\t8: bgez $t7, 2f\n\tandi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(g_sinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(g_sinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6\n\t7: j 3f\n\tsra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(g_sinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(g_sinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })

#define rte_rot_y_rows_t(p, c, s) ({ register s32 _c asm("$8"); register s32 _s asm("$9"); _c = (c); _s = (s); __asm__ volatile ("lh $t2, 6(%0)\n\tlh $t5, 12(%0)\n\tmultu $t0, $t2\n\tlh $t3, 8(%0)\n\tlh $t6, 14(%0)\n\tmflo $t8\n\tlh $t4, 10(%0)\n\tlh $t7, 16(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 6(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 8(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 10(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 12(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 14(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 16(%0)" :: "r" (p), "r" (_c), "r" (_s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); })
#define rte_rot_y_head5(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\t9: bgez $t7, 1f\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\t8: bgez $t7, 2f\n\tandi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(g_sinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(g_sinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t1, $t6, 16\n\t7: j 3f\n\tsra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(g_sinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(g_sinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t7, $t8, 16\n\tnegu $t1, $t7\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })
#define rte_rot_y_head6(a0, a1, cos, sin, ret) ({ register Matrix *_ret asm("$2"); register s32 _cos asm("$8"); register s32 _sin asm("$9"); __asm__ volatile ("addu $t7, %3, $zero\n\taddu $v0, %4, $zero\n\t9: bgez $t7, 1f\n\tandi $t9, $t7, 0xFFF\n\tnegu $t7, $t7\n\t8: bgez $t7, 2f\n\tandi $t7, $t7, 0xFFF\n\t2: sll $t8, $t7, 2\n\tlui $t9, %%hi(g_sinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(g_sinCosTable)($t9)\n\tnop\n\tsll $t6, $t9, 16\n\tsra $t6, $t6, 16\n\tnegu $t1, $t6\n\t7: j 3f\n\tsra $t0, $t9, 16\n\t1: sll $t8, $t9, 2\n\tlui $t9, %%hi(g_sinCosTable)\n\taddu $t9, $t9, $t8\n\tlw $t9, %%lo(g_sinCosTable)($t9)\n\tnop\n\tsll $t8, $t9, 16\n\tsra $t1, $t8, 16\n\tsra $t0, $t9, 16\n\t3:" : "=r" (_ret), "=r" (_cos), "=r" (_sin) : "r" (a0), "r" (a1) : "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); (ret) = _ret; (cos) = _cos; (sin) = _sin; })
#define rte_rot_y_rows2(p, c, s) ({ register s32 _c asm("$8"); register s32 _s asm("$9"); _c = (c); _s = (s); __asm__ volatile ("lh $t2, 0(%0)\n\tlh $t5, 0xC(%0)\n\tmultu $t0, $t2\n\tlh $t3, 2(%0)\n\tlh $t6, 0xE(%0)\n\tmflo $t8\n\tlh $t4, 4(%0)\n\tlh $t7, 0x10(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 0(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 2(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 4(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 0xC(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 0xE(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 0x10(%0)" :: "r" (p), "r" (_c), "r" (_s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); })
#define rte_rot_xy_rows2(p, c, s) ({ register s32 _c asm("$8"); register s32 _s asm("$9"); _c = (c); _s = (s); __asm__ volatile ("lh $t2, 0(%0)\n\tlh $t5, 6(%0)\n\tmultu $t0, $t2\n\tlh $t3, 2(%0)\n\tlh $t6, 8(%0)\n\tmflo $t8\n\tlh $t4, 4(%0)\n\tlh $t7, 0xA(%0)\n\tmultu $t1, $t5\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t3\n\tsh $t8, 0(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t6\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t0, $t4\n\tsh $t8, 2(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t1, $t7\n\tnop\n\tnop\n\tmflo $t9\n\tsubu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t2\n\tsh $t8, 4(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t5\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t3\n\tsh $t8, 6(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t6\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tmultu $t1, $t4\n\tsh $t8, 8(%0)\n\tnop\n\tmflo $t8\n\tnop\n\tnop\n\tmultu $t0, $t7\n\tnop\n\tnop\n\tmflo $t9\n\taddu $t9, $t8, $t9\n\tsra $t8, $t9, 12\n\tsh $t8, 0xA(%0)" :: "r" (p), "r" (_c), "r" (_s) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); })
#define rte_rot484_body(a0, a1, ret) ({ register void *_a0 asm("$4"); register void *_a1 asm("$5"); register void *_ret asm("$2"); _a0 = (a0); _a1 = (a1); __asm__ volatile ( \
"lh $t7, 0(%1)\n\t" \
"addu $v0, %2, $zero\n\t" \
"9: bgez $t7, rte484x_pos\n\t" \
"andi $t9, $t7, 0xFFF\n\t" \
"negu $t7, $t7\n\t" \
"8: bgez $t7, rte484x_neg\n\t" \
"andi $t7, $t7, 0xFFF\n\t" \
"rte484x_neg: sll $t8, $t7, 2\n\t" \
"lui $t9, %%hi(g_sinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(g_sinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t6, $t9, 16\n\t" \
"sra $t6, $t6, 16\n\t" \
"negu $t3, $t6\n\t" \
"7: j 3f\n\t" \
"sra $t0, $t9, 16\n\t" \
"rte484x_pos: sll $t8, $t9, 2\n\t" \
"lui $t9, %%hi(g_sinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(g_sinCosTable)($t9)\n\t" \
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
"lui $t9, %%hi(g_sinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(g_sinCosTable)($t9)\n\t" \
"nop\n\t" \
"sll $t8, $t9, 16\n\t" \
"sra $t8, $t8, 16\n\t" \
"negu $t4, $t8\n\t" \
"7: j 3f\n\t" \
"sra $t1, $t9, 16\n\t" \
"rte484y_pos: sll $t8, $t9, 2\n\t" \
"lui $t9, %%hi(g_sinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(g_sinCosTable)($t9)\n\t" \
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
"lui $t9, %%hi(g_sinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(g_sinCosTable)($t9)\n\t" \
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
"lui $t9, %%hi(g_sinCosTable)\n\t" \
"addu $t9, $t9, $t8\n\t" \
"lw $t9, %%lo(g_sinCosTable)($t9)\n\t" \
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

#define checkrect_tail4(p, buf) __asm__ volatile ("lh $5, 0(%1)\n\tlh $6, 2(%1)\n\tlh $7, 4(%1)\n\tlh $2, 6(%1)\n\tlui $3, %%hi(g_gpuDebugPrintf)\n\tlw $3, %%lo(g_gpuDebugPrintf)($3)\n\tlui $4, %%hi(g_rectCoordFormat)\n\taddiu $4, $4, %%lo(g_rectCoordFormat)\n\tjalr $3\n\tsw $2, 16($29)" : "=m" (buf) : "r" (p) : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory")

#define dev_hi95b() ({ register s32 _r asm("$5"); __asm__ ("lui $5, %%hi(deviceNameBuffer)" : "=r"(_r)); _r; })

#define spu79498_final284(v, a) do { register u32 _a asm("$5"); register s32 _v asm("$2"); _a = (u32)(a); __asm__ volatile ("lui $2, %%hi(g_spuKonState)\n\tlw $2, %%lo(g_spuKonState)($2)\n\tnor $3, $0, $5\n\tand $2, $2, $3" : "=r" (_v) : "r" (_a) : "$3", "memory"); (v) = _v; } while (0)

#define get_gp_v0() ({ register u32 _v asm("$2"); __asm__ volatile ("addu $2, $28, $0" : "=r" (_v)); _v; })

#define force_ptr_from(base, off) ({ unsigned char* force_ptr_a = (unsigned char*)(base) + (off); __asm__("" : "=r"(force_ptr_a) : "0"(force_ptr_a)); (void*)force_ptr_a; })

#define pin_ptr_a1(x) ({ register void *_p asm("$5"); _p = (void *)(x); __asm__ volatile ("" : "=r" (_p) : "0" (_p)); _p; })

#define store_total_at_dep(v) do { s32 _tv = (v); register u8 *_atp asm("$1"); __asm__ volatile ("lui $1, %%hi(gPadActuatorTotal)" : "=r"(_atp) : "r"(_tv)); *(s32 *)(_atp) = _tv; } while (0)
#define asm_noreorder_tail() __asm__ volatile (".set\tnoreorder")
#define tail97_clear6() __asm__ volatile ("li $2,1\n\tli $3,5\n\taddiu $4,$16,5\n.L97ffc_tail:\n\tsb $2,87($4)\n\taddiu $3,$3,-1\n\tbgez $3,.L97ffc_tail\n\taddiu $4,$4,-1\n\t.reloc 0x110, R_MIPS_LO16, gPadActuatorTotal\n\t.reloc 0x228, R_MIPS_LO16, gPadActuatorTotal" : : : "$2","$3","$4","memory")

/* Door-transition camera work (g_doorWork at 0x800DCB98) and the view matrix it feeds
 * (D_800DCB60).  The cut record (Rcut) is the room camera record of the door being passed. */
typedef struct Rcut {
    u16 end_flg;       /* 0x00 */
    u16 ViewR;         /* 0x02: GTE projection distance, in 1/128 units */
    s32 View_p[3];     /* 0x04: camera position */
    s32 View_r[3];     /* 0x10: camera look-at target */
    u32 *pSp;          /* 0x1C */
} Rcut;

typedef struct DoorWork {
    Rcut rcut;         /* 0x00 */
    s32 dist;          /* 0x20: orbit distance along the view direction */
    s16 dir;           /* 0x24: base view angle */
    u16 dir_add;       /* 0x26: extra angle from the character facing */
    s32 dist_step;     /* 0x28: per-frame distance change */
    s32 py_add;        /* 0x2C: camera Y offset from the door */
    s32 ry_add;        /* 0x30: target Y offset from the door */
    s32 py;            /* 0x34: camera base Y */
    s32 ry;            /* 0x38: target base Y */
    u8 cnt;            /* 0x3C: transition frames left */
    u8 cnt_max;        /* 0x3D: transition length */
    u8 rno;            /* 0x3E */
    u8 flg;            /* 0x3F: 0x40 = door opening */
    s32 cx;            /* 0x40: orbit centre X, smoothed toward the character */
    s32 cz;            /* 0x44: orbit centre Z, smoothed toward the character */
    u32 clear_time;    /* 0x48 */
} DoorWork;

typedef struct ViewMatrix {
    s16 m[3][3];       /* 0x00: GTE rotation matrix */
    s16 pad;           /* 0x12 */
    s32 t[3];          /* 0x14: GTE translation */
} ViewMatrix;

/* 2D sprite drawing (putSpritePacket and the GPU command builders it calls).
 * A SpriteEnv is the first 0x1C bytes of the sprite work struct; the GPU packet
 * it generates into is written right after it. */
typedef struct Rect16 {
    u16 x, y, w, h;
} Rect16;

typedef struct SpriteEnv {
    s16 clipX;      /* 0x00: clipping rectangle, screen space */
    s16 clipY;      /* 0x02 */
    u16 clipW;      /* 0x04 */
    u16 clipH;      /* 0x06 */
    s16 ofsX;       /* 0x08: drawing offset */
    s16 ofsY;       /* 0x0A */
    s16 twX;        /* 0x0C: texture window offset X */
    s16 twY;        /* 0x0E: texture window offset Y */
    s16 twW;        /* 0x10: texture window width */
    s16 twH;        /* 0x12: texture window height */
    u16 tpage;      /* 0x14: texture page */
    u8 dtd;         /* 0x16: dither flag */
    u8 dfe;         /* 0x17: draw-to-display flag */
    u8 isbg;        /* 0x18: non-zero also draws the background fill */
    u8 r0;          /* 0x19: fill colour */
    u8 g0;          /* 0x1A */
    u8 b0;          /* 0x1B */
} SpriteEnv;

/* Polygon-effect quad and its work entry (the static g_polyEff effect and
 * the effect array share this shape).  The colour word of each vertex keeps
 * the GPU code byte in its top 8 bits. */
typedef struct PolyGt4 {
    u32 tag;        /* 0x00: ordering-table link */
    u32 color0;     /* 0x04: r0,g0,b0,code */
    s16 x0, y0;     /* 0x08: screen position */
    u8 u0, v0;      /* 0x0C: texture UV */
    u16 clut;       /* 0x0E */
    u32 color1;     /* 0x10 */
    s16 x1, y1;     /* 0x14 */
    u8 u1, v1;      /* 0x18 */
    u16 tpage;      /* 0x1A */
    u32 color2;     /* 0x1C */
    s16 x2, y2;     /* 0x20 */
    u8 u2, v2;      /* 0x24 */
    u16 pad26;      /* 0x26 */
    u32 color3;     /* 0x28 */
    s16 x3, y3;     /* 0x2C */
    u8 u3, v3;      /* 0x30 */
    u16 pad32;      /* 0x32 */
} PolyGt4;

/* Short 3D vector: a Psy-Q SVECTOR. */
typedef struct ShortVec3 {
    s16 x, y, z, pad;
} ShortVec3;

/* One polygon-effect entry: orientation/position, a colour, the four-corner
 * template and the two texture quads it drives. */
typedef struct PolyEff {
    ShortVec3 *pSv4;   /* 0x00: four corner vectors */
    s16 cdirX;         /* 0x04: rotation */
    s16 cdirY;         /* 0x06 */
    s16 cdirZ;         /* 0x08 */
    s8 beFlg;          /* 0x0A */
    s8 reserved0B;     /* 0x0B */
    s16 posX;          /* 0x0C: position */
    s16 posY;          /* 0x0E */
    s16 posZ;          /* 0x10 */
    s8 reserved12;     /* 0x12 */
    s8 reserved13;     /* 0x13 */
    u32 rgb;           /* 0x14 */
    PolyGt4 prim[2];   /* 0x18 */
} PolyEff;

/* Death-demo camera (gDiedemoCamera + 0x1B4 holds the live state; the cut
 * table starts at gDiedemoCutTableBase + 0x64, 15 entries of 0x1C bytes). */
typedef struct DiedemoVec3 {
    s32 x, y, z;
} DiedemoVec3;

typedef struct DiedemoCut {
    s32 orbitDist;      /* 0x00: initial orbit distance */
    s32 orbitDistStep;  /* 0x04: orbit distance change per frame */
    u16 eyeYOfs;        /* 0x08: initial eye Y offset */
    u16 angleStepA;     /* 0x0A */
    u16 angleA;         /* 0x0C */
    u16 angleStepB;     /* 0x0E */
    u16 angleB;         /* 0x10 */
    s16 eyeYBase;       /* 0x12: added to the target Y for the eye */
    u16 unk14;          /* 0x14 */
    s16 mode;           /* 0x16: actor list the target index refers to */
    s16 index;          /* 0x18: target actor index */
    u16 unk1A;          /* 0x1A */
} DiedemoCut;

typedef struct DiedemoViewWork {
    s32 unk00;          /* 0x00 */
    DiedemoVec3 eye;    /* 0x04 */
    DiedemoVec3 tgt;    /* 0x10 */
} DiedemoViewWork;

typedef struct DiedemoCameraState {
    s16 eyeYOfs;        /* 0x00: eye Y offset, accumulated every frame */
    u16 unk02;          /* 0x02 */
    s32 unk04;          /* 0x04 */
    DiedemoViewWork work; /* 0x08 */
    s32 unk24;          /* 0x24 */
    s32 orbitDist;      /* 0x28: orbit radius around the target */
    s16 orbitAngle;     /* 0x2C: orbit angle */
    u16 orbitAngleStep; /* 0x2E: orbit angle change per frame */
    s32 orbitDistStep;  /* 0x30: orbit radius change per frame */
    u8 targetList;      /* 0x34: bit 0 selects the actor list */
    u8 unk35;           /* 0x35 */
    u16 eyeYOfsStep;    /* 0x36: eye Y offset change per frame */
    s32 unk38;          /* 0x38 */
    DiedemoCut *cut;    /* 0x3C: current camera cut */
} DiedemoCameraState;

/* Scene-task start request forwarded to initSceneTask: which task level to run
 * and the event/entry id handed to it. */
typedef struct SceneTaskRequest {
    u16 level;     /* 0x00: task level to start */
    u8 pad02;      /* 0x02 */
    u8 event;      /* 0x03: event id passed with the level */
} SceneTaskRequest;

/* gSysFlags bit that suppresses scene-task requests (set while the scene is
 * being rebuilt/reloaded). */
#define SYS_FLAG_NO_SCENE_TASK 0x02000000

/* Select-screen text: a 7x20 character grid with per-character attributes, decoded from a
 * control-code string and turned into sprite records by the renderer. */
typedef struct SelectMojiRec {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 u;
    u8 v;
    u16 clut;
    u8 ot;      /* 0x0C: ordering-table depth */
    u8 code;    /* 0x0D: sprite primitive code offset (0x64 base) */
    u8 color;   /* 0x0E: grey colour */
    u8 vis;     /* 0x0F: non-zero draws this record */
} SelectMojiRec;

typedef struct SelectMoji {
    u8 Col;                /* 0x000: text cursor column (0..19) */
    u8 Row;                /* 0x001: text cursor row (0..6) */
    u8 Pad002;
    u8 Blink;              /* 0x003: cursor blink phase; bit 4 shows the cursor */
    u8 Text[140];          /* 0x004: 7 rows x 20 decoded characters */
    u8 Attr[140];          /* 0x090: per-character colour attribute */
    u8 Wait;               /* 0x11C: frames left before the next character */
    u8 Color;              /* 0x11D: attribute set by the '|' code */
    u8 Pad11e[2];
    u8 *pStr;              /* 0x120: string being decoded */
    u8 *pCur;              /* 0x124: next character to decode */
    SelectMojiRec Rec[141]; /* 0x128: per-character sprite records */
} SelectMoji;

/* One 4-word variable-size sprite packet: tag, code/colour, position, UV/CLUT, size. */
typedef struct SelectSpritePacket {
    u32 tag;     /* 0x00: ordering-table link; top byte = 4 words follow */
    u32 code;    /* 0x04: primitive code and colour */
    u32 xy;      /* 0x08: x, y */
    u32 uvClut;  /* 0x0C: u, v, clut */
    u32 wh;      /* 0x10: w, h */
} SelectSpritePacket;

/* Select-screen work behind g_selectMojiWork: the decoded text records followed
 * by the double-buffered GPU packet areas they are rendered into. */
typedef struct SelectScreenWork {
    SelectMoji moji;                   /* 0x000: text grid and character records */
    u32 drawMode[2][8][3];             /* 0x9F8: draw-mode packets per buffer (tag, mode, tpage) */
    SelectSpritePacket sprite[2][141]; /* 0xAB8: 141 sprite packets per draw buffer */
} SelectScreenWork;

/* Ordering-table entry for the current draw buffer: two tables of 0x400
 * entries (4 bytes each) start 0x23B4 bytes before gDrawBufferId. */
#define OT_ENTRY(ot) ((void *)((gDrawBufferId[0] << 12) + (s32)(&gDrawBufferId[0] - 0x23B4) + (ot) * 4))
#define SELECT_OT_ENTRY(ot) OT_ENTRY(ot)

/* Mizu (water surface): mizuU0..mizuV3 are the 8 columns of a 13-row UV table,
 * each row holding the four corner UV pairs (u0,v0,u1,v1,u2,v2,u3,v3) of a
 * PolyGt4 water cell.  Values run 0..18 and are scaled to 0..127 when stored. */

/* Ticks of the frame counter (vblankTimer(-1)) after which a CD read that has
 * made no progress is treated as failed.  Shared by the CD streaming read engine. */
#define CD_READ_TIMEOUT 0x4B0

/* gSysFlag[0] bits shared by the title/CD load tasks. */
#define SYS_FLAG_TITLE_LOADING 0x08000000

/* Q12 fixed-point trig lookup tables shared by cosQ12/sinQ12.  gSinTable holds the
 * first quadrant (0x000..0x400); the other names alias it at quadrant offsets. */
extern s16 gSinTable[];
extern s16 gCosTableQ2[];
extern s16 gCosTableQ4[];

/* SPU memory block entry: flags|size in the top bits, offset in the low bits.
 * bit 0x80000000 = allocated, bit 0x40000000 = end-of-list marker. */
typedef struct SpuMemEntry {
    u32 flagsSize;   /* 0x00: bit 0x80000000 = used, bit 0x40000000 = terminator, else size */
    u32 offset;      /* 0x04: block offset in SPU memory */
} SpuMemEntry;

/* BCD-encoded CD time: three bytes minute:second:frame, each a packed BCD digit pair. */
typedef struct BcdTime {
    u8 minute;   /* 0x00: packed BCD minutes */
    u8 second;   /* 0x01: packed BCD seconds */
    u8 frame;    /* 0x02: packed BCD frames (75 per second) */
} BcdTime;

/* Pad control block: f36 is a mode flag, f3C is a command/buffer pointer whose top
 * nibble selects the pad mode (8 = digital mode).  Used by padProcessCommand and
 * padExecCommand. */
typedef struct PadControl {
    u8 pad00[0x36];
    u8 modeFlg;      /* 0x36 */
    u8 pad37[5];
    u8 *cmdPtr;      /* 0x3C: command buffer; top nibble = pad mode */
} PadControl;

/* Door EX clear-time text line: screen position, typing cursor and characters left. */
typedef struct DoorExLine {
    s16 X;   /* 0x00: screen X */
    s16 Y;   /* 0x02: screen Y */
    u16 Idx; /* 0x04: next character to type */
    u16 Cnt; /* 0x06: characters left to type */
} DoorExLine;

/* PSX TMD model file: a header followed by an array of objects, each object
 * holding the base offsets and counts of its vertex, normal and primitive arrays. */
typedef struct TmdObject {
    s32 vertTop;
    s32 nVert;
    s32 normTop;
    s32 nNorm;
    s32 primTop;
    s32 nPrim;
    s32 scale;
} TmdObject;

typedef struct TmdHeader {
    s32 id;
    s32 flags;
    s32 nObj;
    TmdObject obj[1];
} TmdHeader;

/* Enemy AI turn-and-decide work (overlaid on enemy work, used by enemyAiTurnAndDecide) */
typedef struct EnemyTurnWork {
    char pad0[0x4];
    s32 routine;              /* 0x04: current routine/state */
    char pad8[0x6E];
    u16 dir;                  /* 0x76: current facing angle (Cdir_y) */
    char pad78[0x98];
    s32 activeFlag;           /* 0x110: bit 0 = enemy active/enabled */
    char pad114[0xB0];
    s16 targetX;              /* 0x1C4: target point X */
    s16 targetZ;              /* 0x1C6: target point Z */
    char pad1C8[0x54];
    u16 flags;                /* 0x21C: bit 0x1000 = turning in progress */
    u16 distToPlayer;         /* 0x21E: distance to player */
    s16 targetAngle;          /* 0x220: target angle for turning */
    char pad222[0x2];
    u16 turnTimer;            /* 0x224: turn timer counter */
} EnemyTurnWork;

/* 3x3 rotation plus translation: the Psy-Q MATRIX layout (0x20 bytes). */
typedef struct Matrix3x3 {
    s16 m[3][3];  /* 0x00 */
    s16 pad12;    /* 0x12 */
    s32 t[3];     /* 0x14 */
} Matrix3x3;

/* Attached part of an actor (model/object): its matrix relative to the actor
 * and the composed world matrix effects are spawned from. */
typedef struct ActorPart {
    u8 pad00[0x18];
    Matrix3x3 local;  /* 0x18 */
    u8 pad38[0x10];
    Matrix3x3 world;  /* 0x48 */
} ActorPart;

/* Actor fields used by spawnActorParticleBurst (player and enemy work share them). */
typedef struct ActorEffect {
    u8 pad00[0x24];
    Matrix3x3 pose;     /* 0x24: world pose */
    u8 pad44[0x32];
    u16 dirY;           /* 0x76: facing angle */
    u8 pad78[0x94];
    u16 posY;           /* 0x10C */
    u8 pad10E[0x8A];
    ActorPart *pPart;   /* 0x198 */
} ActorEffect;

/* Player climb work offsets (updatePlayerClimb / updatePlayerClimbState).
 * These are pure preprocessor macros, so they do not change code generation. */
#define PL_CLIMB_STATE      6     /* u8: 0 = initialise climb, 1 = turn, 2 = move */
#define PL_CLIMB_TABLE_IDX  8     /* u8: index into gClimbDirTable */
#define PL_CLIMB_DIR        0x144 /* s16: sign bit picks the turn direction */
#define PL_CLIMB_UNK_148    0x148 /* s16: cleared when a climb starts */
#define PL_CLIMB_TARGET_Y   0x14C /* s32: climb target height */
#define PL_CLIMB_TARGET_X   0x180 /* s32: climb target X */
#define PL_CLIMB_TARGET_Z   0x184 /* s32: climb target Z */
#define PL_LEDGE_FLAG       0x112 /* u16: bit 0x10 = ledge climb ready */
#define PL_ACTION           5     /* u8: player action/motion */
#define PL_CLIMB_BIT_IDX    0x1CB /* u8: bit index into gClimbFlags */
#define PL_CLIMB_FLAG2      0x1CC /* u16: bit 4 forces state 2 */

/* CD command ring: 64 entries; indices are masked to find how many commands are pending. */
#define CD_CMD_QUEUE_SIZE 64
#define CD_CMD_QUEUE_MASK (CD_CMD_QUEUE_SIZE - 1)

/* Polls of checkGpuTimeoutExpired after which a stuck GPU/CD operation is treated as failed. */
#define GPU_TIMEOUT_SPIN_MAX 0xF0000

/* DPCR bit that enables the GPU DMA channel (DMA2). */
#define DMA_DPCR_DMA2_ENABLE 0x800

/* Status-screen sprite banks.  The status screen fills two fixed buffers with
 * small sprite records that it later links into the GPU display list; each
 * record starts with a primitive code, a colour and a blend attribute, and the
 * 0x14-byte records also carry texture UV, a CLUT and a size. */
typedef struct StatusSprt {
    u8 pad0[3];
    u8 code;     /* 0x03: primitive/attribute code */
    u8 r;        /* 0x04: colour */
    u8 g;        /* 0x05 */
    u8 b;        /* 0x06 */
    u8 attr07;   /* 0x07: blend/ordering attribute */
    u8 pad8[4];
    u8 u;        /* 0x0C: texture UV */
    u8 v;        /* 0x0D */
    u16 clut;    /* 0x0E: palette id */
    u16 w;       /* 0x10: size */
    u16 h;       /* 0x12 */
} StatusSprt;

typedef struct StatusCell8 {
    u8 pad0[3];
    u8 code;     /* 0x03: primitive/attribute code */
    u8 r;        /* 0x04: colour */
    u8 g;        /* 0x05 */
    u8 b;        /* 0x06 */
    u8 attr07;   /* 0x07: blend/ordering attribute */
    u8 pad8[8];
} StatusCell8;

/* CC sprite subsystem: a pool of animated sprite parts (g_ccWork) drawn into a
 * small double-buffered ordering table (g_ccRenderWork).  The draw-buffer byte
 * at g_ccRenderWork + 0x3B0 is gDrawBufferId. */
typedef struct CcPartAnimState {
    u8 ctrl;       /* 0x00: driver bits: 0x80 frame counter, 0x40 texture frame */
    u8 frame;      /* 0x01: current animation frame */
    u8 wait;       /* 0x02: frames per animation step */
    u8 numFrames;  /* 0x03: steps per animation cycle / texture tile number */
} CcPartAnimState;

typedef struct CcPart {
    CcPartAnimState anim;  /* 0x00 */
    u16 posX;              /* 0x04: screen position */
    u16 posY;              /* 0x06 */
    u32 packet[2][6];      /* 0x08: sprite packet per draw buffer */
    RectS16 rect[2];       /* 0x38: texture source rect per draw buffer */
    void *pOm;             /* 0x48 */
} CcPart;

typedef struct CcWork {
    CcPart parts[30];      /* 0x000 */
    u8 pad[2];             /* 0x8F4 */
    u8 partCount;          /* 0x8F6: number of active parts */
} CcWork;

typedef struct CcRenderWork {
    u32 ot[2][16];         /* 0x000: ordering table per draw buffer */
    u8 pad[0x330];         /* 0x080 */
    u8 drawBufferId;       /* 0x3B0: current draw buffer (gDrawBufferId) */
} CcRenderWork;

/* Message window work behind gMessageWork: 364 character sprite records (the
 * decoded text, one 16-byte record per character slot), the draw-mode packets
 * for both draw buffers, then one buffer of 5-word GPU sprite packets per
 * draw buffer.  buildMessageSprites turns the records into packets. */
typedef struct MessageWork {
    u8 pad000[0x300];
    SelectMojiRec sprite[364];  /* 0x0300: character sprite records */
    u32 drawMode[2][8][3];      /* 0x19C0: draw-mode packets per draw buffer */
    SelectSpritePacket buffer[2][364]; /* 0x1A80: sprite packet buffers */
} MessageWork;

/* Player/work fields within gGpuWork used by the v-cut trigger scan (Disc 2 layout).
 * Player work starts at gGpuWork + 0x3A10: Pos_x at +0x38 (= 0x3A48), Pos_z at +0x40,
 * nFloor at +0x106 (= 0x3B16).  PLAYER_FLOOR_CUR sits just before the player block. */
#define PLAYER_FLOOR_CUR   0x3A0A   /* u8: current floor; ends the v-cut entry scan */
#define PLAYER_FLOOR_ENTRY 0x3B16   /* u8: floor an entry must match (0xFF = any) */
#define PLAYER_POS_XZ      0x3A48   /* s32 x at +0, s32 z at +8: player horizontal position */

/* One 0x14-byte v-cut trigger entry in the g_vcutEntry table.  The quad test runs
 * in the horizontal (X/Z) plane against the player position. */
typedef struct VcutEntry {
    u8  enabled;       /* 0x00: non-zero = active trigger */
    u8  floor;         /* 0x01: required floor, 0xFF = any */
    u8  cutId;         /* 0x02: cut id this entry belongs to */
    u8  nextCutId;     /* 0x03: cut id to advance to when triggered */
    s16 x0, z0;        /* 0x04: quad corner 0 */
    s16 x1, z1;        /* 0x08: quad corner 1 */
    s16 x2, z2;        /* 0x0C: quad corner 2 */
    s16 x3, z3;        /* 0x10: quad corner 3 */
} VcutEntry;

/* Task control block for the game's three-slot task scheduler (gTaskList;
 * gCurrentTask points at the slot being run).  status 2 starts the task,
 * 1 sleeps it for sleepTime frames, 4 exits it, and the scheduler retires a
 * finished slot with 0x7F.  Bit 0x40 of status marks the task suspended
 * (taskSuspend sets it, taskSignal clears it).  param0..param2 are handed to the task's start
 * routine and id is the handle it returns. */
typedef struct TaskControl {
    u16 status;      /* 0x00 */
    u16 sleepTime;   /* 0x02: frames left while status == 1 */
    s32 param0;      /* 0x04: first start-routine argument */
    s32 id;          /* 0x08: handle returned by the start routine */
    u8 pad0C[4];     /* 0x0C */
    s32 param1;      /* 0x10: second start-routine argument */
    u8 pad14[0x30];  /* 0x14 */
    s32 param2;      /* 0x44: third start-routine argument */
    u8 pad48[8];     /* 0x48 */
    s32 resumePc;    /* 0x50: resume PC saved by taskSleep */
    u8 pad54[0x2C];  /* 0x54 */
} TaskControl;

/* Door/part rotation work (Disc 2 layout).  var_s0 points at one of several
 * rotation blocks within the actor/motion part; the block holds a busy flag,
 * a stepped angle, an accumulated angle and a matrix destination. */
#define ROT_BUSY       0x7A   /* s8: non-zero = rotation in progress */
#define ROT_ANGLE      0x86   /* u16: per-step angle delta (signed) */
#define ROT_ACCUM      0x6A   /* u16: accumulated rotation */
#define ROT_MATRIX_DST 0x68   /* void*: destination matrix for RotMatrix */
#define ROT_MATRIX_SRC 0x18   /* void*: angle source block fed to RotMatrix */

/* Part state at +0x10E (u16): low 12 bits = part kind; 0x12 is the rotating-door kind. */
#define PART_KIND_ROTATING_DOOR 0x12

/* Part base at +0x198: s32 pointer to the per-part work area.  Rotation work
 * sits at +0xAC0 (+0xD70 for the alternating kind, +0xAC more for kind 0xE). */

/* CD drive work area (gCd at 0x800D52B8): the state of the current CD read or
 * XA stream, the command result/parameter bytes, the 2 KiB sector work buffer
 * and the XA filter.  The ring-buffer bookkeeping after the filter is shared
 * with the streaming reader. */
typedef struct CdLoc {
    u8 minute, second, sector, pad;
} CdLoc;

typedef struct CdFilter {
    u8 file;    /* XA file number */
    u8 chan;    /* XA channel */
    u8 pad[6];
} CdFilter;

typedef struct CdWork {
    u8 Cd_rtn_no;        /* 0x00: file-read return code (0 done, 1 busy, ...) */
    u8 Xa_rtn_no;        /* 0x01: XA/stream state: 0 idle, 1 waiting, 2 reading, 3 stopped/error */
    u8 Check_sum_flg;    /* 0x02 */
    u8 Type;             /* 0x03: read type */
    CdLoc Fpos;          /* 0x04: drive position for seek/read commands */
    u32 Fsize;           /* 0x08: file size in bytes */
    u32 Fsize_now;       /* 0x0C: bytes left in the current request */
    u32 Fsize_read;      /* 0x10: bytes transferred so far */
    u32 Fsector;         /* 0x14: first sector of the file */
    u16 Fsector_num;     /* 0x18: sectors left */
    u16 Fsector_read;    /* 0x1A: sectors read so far */
    u16 Fno;             /* 0x1C: file number */
    u8 Fsum;             /* 0x1E: expected checksum */
    u8 Sum;              /* 0x1F: running checksum */
    u32 Sum_cnt;         /* 0x20 */
    u32 Start_sector;    /* 0x24: first sector of the read range */
    u32 Current_sector;  /* 0x28: sector being read */
    u32 End_sector;      /* 0x2C: last sector of the read range */
    u32 *Read_adr;       /* 0x30: destination buffer (Buff_adr in the stream reader) */
    u8 Use_mode;         /* 0x34: 1 = XA stream mode */
    u8 Time_ctr;         /* 0x35: ready polls since the last progress */
    u8 Limit_break;      /* 0x36 */
    u8 Status;           /* 0x37: drive status from the last command */
    u8 Result[12];       /* 0x38: command result bytes */
    u8 Param[4];         /* 0x44: command parameter bytes */
    u8 Work_buf[2048];   /* 0x48: sector work buffer */
    CdFilter Filter;     /* 0x848: XA filter (file/channel) */
    u32 Cdvol;           /* 0x850: CD audio volume */
    u8 *Buff_adr;        /* 0x854: ring-buffer base for streamed sectors */
    u8 Write_ctr;        /* 0x858: next ring slot to fill */
    u8 pad859[3];        /* 0x859 */
    u8 Ring_status[12];  /* 0x85C: per-slot state (0 = empty) */
    u16 Ring_size[12];   /* 0x868: bytes in each ring slot */
} CdWork;

/* Get Data Location (CdlGetlocL): returns the current position while reading. */
#define DslGetlocL 0x11

/* CD audio volume: one byte per channel (four channels). */
typedef struct CdVolume {
    u8 vol0;   /* 0x00: channel 0 volume */
    u8 vol1;   /* 0x01: channel 1 volume */
    u8 vol2;   /* 0x02: channel 2 volume */
    u8 vol3;   /* 0x03: channel 3 volume */
} CdVolume;

/* Enemy range: base pointer plus one-past-the-end pointer into the array of enemy pointers. */
typedef struct EnemyPtrRange {
    void **ppEnemy_end;
    unsigned char pad[0x1ADC];
    void *pEnemy[1];
} EnemyPtrRange;

/* Enemy header fields used by the enemy scan: active flag in Be_flg bit 0, and the enemy ID. */
typedef struct EnemyHeader {
    unsigned int Be_flg;
    unsigned char pad[4];
    unsigned char Id;
} EnemyHeader;

/* Axis-aligned rectangle in the XZ plane: near corner (x, z) plus extents.
 * The extents are signed because the game sign-extends them. */
typedef struct RectXZ {
    s16 x;
    s16 z;
    s16 w;
    s16 d;
} RectXZ;

/* Object/model work block initialised by the one-shot model setup routines
 * (setupModelPartAngles and its neighbours).  Only the fields those routines touch
 * are named; everything else is opaque. */
typedef struct ModelSetupWork {
    u8 pad000[0x76];
    u16 dir;           /* 0x076: current facing/rotation angle */
    u8 pad078[0xD4];
    u32 flags;         /* 0x14C: object flag word */
    u8 pad150[0x6C];
    u32 color;         /* 0x1BC: packed rgb */
    u8 pad1C0[0x24];
    s16 angleBase;     /* 0x1E4: angle derived from dir (+0x800 = half turn) */
    s16 tiltX;         /* 0x1E6: pitch, in 4096-unit turns */
    s16 rotX;          /* 0x1E8: rotation angles, cleared on setup */
    s16 rotY;          /* 0x1EA */
    u16 shapeFlg;      /* 0x1EC: 0x8000 selects the wide/flat shape */
    u16 pad1EE;
    s16 rotZ;          /* 0x1F0 */
} ModelSetupWork;

/* Display environment (Psy-Q DispEnv, 0x14 bytes): the display rectangle the GPU
 * shows, the screen offset window, and the interlace/24-bit colour flags. */
typedef struct DispEnv {
    RectS16 disp;    /* 0x00: display rectangle (x, y, w, h) */
    RectS16 screen;  /* 0x08: screen offset window */
    u8 isinter;      /* 0x10: interlace flag */
    u8 pad11;        /* 0x11 */
    u8 isrgb24;      /* 0x12: 24-bit colour flag */
    u8 pad13;        /* 0x13 */
} DispEnv;

/* Message request byte gMessageRequest (0x800CFB34).  It is packed: the high
 * nibble is the message id passed to openMessageWindow, and the low 2 bits pick
 * the handler in messageTaskLoop (0 = item-use message, 1 = normal message,
 * 2/3 = end the message task). */

/* Door-demo state byte gDoorDemoFlag (0x800DF300, GAME.Doordemo_flg in the
 * Disc 1 source): 0 idle, 1 wait, 2 screen, 3 player reset, 4 stop, 5 fade in,
 * 6 hold, 7 message windows. */

/* ESP (spark/particle effect) state routine: one entry of the 96-slot dispatch
 * table gEspRoutineTable at 0x8009D824, indexed by gEspWork->Routine_0 (+2).
 * Some callers pass the effect work pointer as the only argument. */
typedef void (*EspRoutine)(void *work);

/* CD driver callback hook (result/sync callbacks): receives the CD command code
 * and the parameter buffer it was issued with. */
typedef void (*CdCallback)(s32 code, u8 *param);

/* Offsets of the two door-examine message lines inside g_messageText, drawn
 * by updateDoorMessage when gGameStatusFlag.m4C32 == 0x34 (lines at y=0xB8
 * and y=0xC8). */
typedef struct DoorMsgOfs {
    s16 line0Ofs;   /* 0x00: offset of first door message line within g_messageText */
    s16 line1Ofs;   /* 0x02: offset of second door message line within g_messageText */
    s16 unk04;      /* 0x04: currently 0 */
} DoorMsgOfs;

/* Message attribute/timer slice of MOJIDISP (gMojiMessAttr at gCharDisp+0x5CA8,
 * right after Mess_pos_y).  The 4-byte symbol packs the attribute word, the
 * typing timer and a padding byte. */
typedef struct MojiAttrTimer {
    u16 attr;   /* 0x00: Mess_attr, display attribute bits */
    s8 timer;   /* 0x02: Timer, character-typing delay */
    u8 dummy;   /* 0x03: padding */
} MojiAttrTimer;

/* Pad-driver port routine slots (gPadGetStatus, gPadSetMode, ...): function
 * pointers installed by padInitDirect.  The mode-set routine takes the pad
 * control block and a mode argument and returns the driver result. */
typedef s32 (*PadSetModeFn)(PadControl *arg0, s32 arg1);

/* CD streaming-read notification callback (cdReadCallback): code 1 = new sector
 * read, 4 = data end, 5 = disk error / retries exhausted; result and pos are the
 * drive status bytes and position buffer. */
typedef void (*CdReadCallback)(s32 code, u8 *result, void *pos);

/* ESP attack/hit volume: the 8-byte block the ESP effect hands to
 * CheckEnemyWeaponHit (whose ATTACK_WORK has the same layout).  It is a
 * centre offset plus radii of the ellipsoid tested against enemies. */
typedef struct EspAttackBox {
    s16 offX;        /* 0x00: box centre offset X */
    s16 offZ;        /* 0x02: box centre offset Z */
    s16 radiusX;     /* 0x04: radius along X */
    s16 halfRadiusZ; /* 0x06: half radius along Z */
} EspAttackBox;
