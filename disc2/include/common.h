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

/* StopRCnt helper: indexed D_800C3938 load through $v0 (Disc 1 stack_95968_mask shifted to Disc 2). */
#define stack_95968_mask(v, p, idx) ({ register s32 *_p asm("$5"); register s32 _i asm("$4"); register s32 _t asm("$3"); _p = (p); _i = (idx); __asm__ volatile ("lui $2, %%hi(D_800C3938)\n\taddu $2, $2, $4\n\tlw $2, %%lo(D_800C3938)($2)\n\tlw $3, 4($5)\n\tnor $2, $0, $2\n\tand $3, $3, $2" : "=r" (_t) : "r" (_p), "r" (_i) : "$2", "memory"); (v) = _t; })

/* SPAD stack trampoline bodies (Disc 2 shifted symbols D_800CFB2C / D_800C3BE0 / D_800CE50C). */
#define spad_set_stack2_body() __asm__ volatile ("lui $a0, 0xEFFF\n\tlui $v1, %%hi(D_800CFB2C)\n\taddiu $v1, $v1, %%lo(D_800CFB2C)\n\tori $a0, $a0, 0xFFFF\n\tlw $v0, 0($v1)\n\tlui $a1, %%hi(D_800CE50C)\n\taddiu $a1, $a1, %%lo(D_800CE50C)\n\tand $v0, $v0, $a0\n\tsw $v0, 0($v1)\n\taddu $t0, $a1, $zero\n\tsw $sp, 0($t0)\n\tlui $a1, %%hi(D_800C3BE0)\n\taddiu $a1, $a1, %%lo(D_800C3BE0)\n\taddu $t0, $a1, $zero\n\tlw $sp, 0($t0)" : : : "$3", "$4", "$2", "$5", "$8", "memory")
#define spad_reset_stack2_body() __asm__ volatile ("lui $v0, %%hi(D_800CFB2C)\n\taddiu $v0, $v0, %%lo(D_800CFB2C)\n\tlui $a0, 0x1000\n\tlw $v1, 0($v0)\n\tlui $a1, %%hi(D_800CE50C)\n\taddiu $a1, $a1, %%lo(D_800CE50C)\n\tor $v1, $v1, $a0\n\tsw $v1, 0($v0)\n\taddu $t0, $a1, $zero\n\tlw $sp, 0($t0)" : : : "$2", "$3", "$4", "$5", "$8", "memory")
#define spad_reset_stack_body() __asm__ volatile ("lui $a0, 0xEFFF\n\tlui $v1, %%hi(D_800CFB2C)\n\taddiu $v1, $v1, %%lo(D_800CFB2C)\n\tori $a0, $a0, 0xFFFF\n\tlw $v0, 0($v1)\n\tlui $a1, %%hi(D_800C3BE0)\n\tlw $a1, %%lo(D_800C3BE0)($a1)\n\tand $v0, $v0, $a0\n\tsw $v0, 0($v1)\n\taddu $sp, $a1, $zero" : : : "$3", "$4", "$2", "$5", "memory")
#define spad_set_stack_body() __asm__ volatile ("lui $v0, %%hi(D_800CFB2C)\n\taddiu $v0, $v0, %%lo(D_800CFB2C)\n\tlui $a0, 0x1000\n\tlw $v1, 0($v0)\n\tlui $a1, %%hi(D_800C3BE0)\n\taddiu $a1, $a1, %%lo(D_800C3BE0)\n\tor $v1, $v1, $a0\n\tsw $v1, 0($v0)\n\taddu $t0, $a1, $zero\n\tsw $sp, 0($t0)\n\tlui $a1, 0x1F80\n\tori $a1, $a1, 0x03FC\n\taddu $sp, $a1, $zero" : : : "$2", "$3", "$4", "$5", "$8", "memory")

/* GTE helpers for sortBombPartsGt3/Gt4 and sortTmdGt3/Gt4Ground (ported from Disc 1). */
#define gte_ldlv0_load(p) __asm__ volatile ("lhu $t5, 4(%0)\n\tlhu $t4, 0(%0)\n\tsll $t5, $t5, 16\n\tor $t4, $t4, $t5\n\tmtc2 $t4, $0\n\tlwc2 $1, 8(%0)" :: "r" (p) : "$12", "$13")
#define gte_ReadRotMatrix_c(m) __asm__ volatile ("cfc2 $t4, $0\n\tcfc2 $t5, $1\n\tsw $t4, 0(%0)\n\tsw $t5, 4(%0)\n\tcfc2 $t4, $2\n\tcfc2 $t5, $3\n\tcfc2 $t6, $4\n\tsw $t4, 8(%0)\n\tsw $t5, 12(%0)\n\tsw $t6, 16(%0)\n\tcfc2 $t4, $5\n\tcfc2 $t5, $6\n\tcfc2 $t6, $7\n\tsw $t4, 20(%0)\n\tsw $t5, 24(%0)\n\tsw $t6, 28(%0)" :: "r" (m) : "$12", "$13", "$14", "memory")

/* Shared helpers ported from Disc 1 context for TaskSleep / Sce_Save. */
#define task_store_ra(p) __asm__ volatile ("addu $8, %0, $0\n\tsw $31, 0($8)" :: "r" (p) : "$8", "memory")
#define gte_decl_u16_a0(p) register u16 p asm("$4")
#define gte_decl_ptr_v1(type, p) register type *p asm("$3")
#define gte_decl_oldv_v1(p) register s32 p asm("$3")

/* GTE read-back store helpers used by SortGT3_lno (func_8002D104). */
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
