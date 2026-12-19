/* identical to func_80075FD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK ;
typedef s8 M2C_UNK8 ;
typedef s16 M2C_UNK16 ;
typedef s32 M2C_UNK32 ;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits ;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits ;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 func_8008F7E0 ( ) ;
extern char D_800AA102 [ ] ;
extern char D_800D4B20 [ ] ;
extern s8 D_800D5BB9 ;
extern s8 D_800D5BBA ;
extern s16 D_800D5C04 ;
extern s16 D_800D5C06 ;
void func_80075F88 ( void ) {
s32 size ;
s32 temp_s5 ;
s32 var_s2 ;
s32 var_s2_b1 ;
s32 var_s4 ;
s32 var_s6 ;
s8 var_s3 ;
u16 temp_s3 ;
void * var_s0 ;
void * var_s0_2 ;
void * var_s0_3 ;
int __repair_constant ;
s32 four2 ;
s32 four3 ;
var_s2 = 2 ;
var_s6 = 4 ;
var_s4 = 0x80 ;
var_s0 = ( void * ) 0x8019C10E ;
size = * ( D_800D4B20 + ( ( D_800D5BB9 * 8 ) + D_800D5BBA ) ) ;
temp_s3 = * ( u16 * ) ( D_800AA102 + ( size * 4 ) ) ;
size = 0x100 ;
temp_s5 = size - temp_s3 ;
__repair_rows_ : {
M2C_FIELD ( var_s0 , u8 * , - 0xB ) = var_s6 ;
M2C_FIELD ( var_s0 , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( var_s0 , u8 * , - 0xA ) = var_s4 ;
M2C_FIELD ( var_s0 , u8 * , - 9 ) = var_s4 ;
M2C_FIELD ( var_s0 , u8 * , - 8 ) = var_s4 ;
M2C_FIELD ( var_s0 , u8 * , - 2 ) = 0 ;
M2C_FIELD ( var_s0 , u8 * , - 1 ) = 0 ;
M2C_FIELD ( var_s0 , u16 * , 2 ) = size ;
M2C_FIELD ( var_s0 , u16 * , 4 ) = temp_s5 ;
M2C_FIELD ( var_s0 , u16 * , 0 ) = func_8008F7E0 ( 0 , 0x1EA ) ;
do {
var_s0 += 0x14 ;
var_s2 -= 1 ;
}
while ( 0 ) ;
}
if ( var_s2 != 0 ) goto __repair_rows_ ;
do {
do {
var_s4 = 0x8019C128 ;
}
while ( 0 ) ;
}
while ( 0 ) ;
var_s2_b1 = 2 ;
four2 = 4 ;
size = 0x80 ;
var_s0_2 = ( void * ) 0x8019C136 ;
__repair_rows : {
s8 temp ;
M2C_FIELD ( var_s0_2 , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( var_s0_2 , u8 * , - 0xB ) = four2 ;
M2C_FIELD ( var_s0_2 , u8 * , - 0xA ) = size ;
M2C_FIELD ( var_s0_2 , u8 * , - 9 ) = size ;
M2C_FIELD ( var_s0_2 , u8 * , - 8 ) = size ;
M2C_FIELD ( var_s0_2 , u8 * , - 2 ) = 0 ;
M2C_FIELD ( var_s0_2 , u8 * , - 1 ) = ( ( s8 ) - ( s8 ) temp_s3 ) ;
M2C_FIELD ( var_s0_2 , u16 * , 2 ) = size ;
M2C_FIELD ( var_s0_2 , u16 * , 4 ) = temp_s3 ;
M2C_FIELD ( var_s0_2 , u16 * , 0 ) = func_8008F7E0 ( 0 , 0x1E9 ) ;
var_s0_2 += 0x14 ;
var_s4 += 0x14 ;
var_s2_b1 -= 1 ;
}
if ( var_s2_b1 != 0 ) goto __repair_rows ;
var_s2 = 2 ;
four3 = 4 ;
do {
var_s2 -= 1 ;
size = 2 ;
var_s0_3 = var_s4 + 0xE ;
loop_6 : M2C_FIELD ( var_s0_3 , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( var_s0_3 , u8 * , - 0xB ) = four3 ;
M2C_FIELD ( var_s0_3 , u8 * , - 0xA ) = 0x80 ;
M2C_FIELD ( var_s0_3 , u8 * , - 9 ) = 0x80 ;
M2C_FIELD ( var_s0_3 , u8 * , - 8 ) = 0x80 ;
M2C_FIELD ( var_s0_3 , u8 * , - 2 ) = ( ( var_s2 + 2 ) * 14 ) ;
M2C_FIELD ( var_s0_3 , u8 * , - 1 ) = 0xC ;
M2C_FIELD ( var_s0_3 , u16 * , 2 ) = 0xC ;
M2C_FIELD ( var_s0_3 , u16 * , 4 ) = 0xD ;
M2C_FIELD ( var_s0_3 , u16 * , 0 ) = func_8008F7E0 ( 0x100 , 0x1EC ) ;
var_s0_3 += 0x14 ;
size -= 1 ;
var_s4 += 0x14 ;
if ( size != 0 ) {
goto loop_6 ;
}
}
while ( var_s2 != 0 ) ;
( * ( u16 * ) & D_800D5C04 ) = 0x19 ;
( * ( u16 * ) & D_800D5C06 ) = 0x1E ;
}
