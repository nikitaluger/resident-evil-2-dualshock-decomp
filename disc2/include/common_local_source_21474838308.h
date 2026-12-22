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
