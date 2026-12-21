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
s32 computeClut ( ) ;
extern char D_800AA102 [ ] ;
extern char g_fileSlot [ ] ;
extern s8 g_fileSelBook ;
extern s8 g_fileSelFile ;
extern s16 D_800D5C04 ;
extern s16 D_800D5C06 ;
/**
 * Initializes the file page's static SPRT primitives: two 256-wide sprites split at the current item's
 * icon height, two 128-wide sprites for the remainder, and four small 12x13 sprites, each with colour,
 * texture coordinates, size and CLUT; finally sets the page origin (D_800D5C04/D_800D5C06).
 */
void initFilePagePrims ( void ) {
s32 n ;
s32 restH ;
s32 count ;
s32 count2 ;
s32 var_s4 ;
s32 tagLen ;
s8 var_s3 ;
u16 splitH ;
void * pPrim ;
void * pPrim2 ;
void * pPrim3 ;
int __repair_constant ;
s32 tagLen2 ;
s32 tagLen3 ;
count = 2 ;
tagLen = 4 ;
var_s4 = 0x80 ;
pPrim = ( void * ) 0x8019C10E ;
n = * ( g_fileSlot + ( ( g_fileSelBook * 8 ) + g_fileSelFile ) ) ;
splitH = * ( u16 * ) ( D_800AA102 + ( n * 4 ) ) ;
n = 0x100 ;
restH = n - splitH ;
__repair_rows_ : {
M2C_FIELD ( pPrim , u8 * , - 0xB ) = tagLen ;
M2C_FIELD ( pPrim , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( pPrim , u8 * , - 0xA ) = var_s4 ;
M2C_FIELD ( pPrim , u8 * , - 9 ) = var_s4 ;
M2C_FIELD ( pPrim , u8 * , - 8 ) = var_s4 ;
M2C_FIELD ( pPrim , u8 * , - 2 ) = 0 ;
M2C_FIELD ( pPrim , u8 * , - 1 ) = 0 ;
M2C_FIELD ( pPrim , u16 * , 2 ) = n ;
M2C_FIELD ( pPrim , u16 * , 4 ) = restH ;
M2C_FIELD ( pPrim , u16 * , 0 ) = computeClut ( 0 , 0x1EA ) ;
do {
pPrim += 0x14 ;
count -= 1 ;
}
while ( 0 ) ;
}
if ( count != 0 ) goto __repair_rows_ ;
do {
do {
var_s4 = 0x8019C128 ;
}
while ( 0 ) ;
}
while ( 0 ) ;
count2 = 2 ;
tagLen2 = 4 ;
n = 0x80 ;
pPrim2 = ( void * ) 0x8019C136 ;
__repair_rows : {
s8 temp ;
M2C_FIELD ( pPrim2 , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( pPrim2 , u8 * , - 0xB ) = tagLen2 ;
M2C_FIELD ( pPrim2 , u8 * , - 0xA ) = n ;
M2C_FIELD ( pPrim2 , u8 * , - 9 ) = n ;
M2C_FIELD ( pPrim2 , u8 * , - 8 ) = n ;
M2C_FIELD ( pPrim2 , u8 * , - 2 ) = 0 ;
M2C_FIELD ( pPrim2 , u8 * , - 1 ) = ( ( s8 ) - ( s8 ) splitH ) ;
M2C_FIELD ( pPrim2 , u16 * , 2 ) = n ;
M2C_FIELD ( pPrim2 , u16 * , 4 ) = splitH ;
M2C_FIELD ( pPrim2 , u16 * , 0 ) = computeClut ( 0 , 0x1E9 ) ;
pPrim2 += 0x14 ;
var_s4 += 0x14 ;
count2 -= 1 ;
}
if ( count2 != 0 ) goto __repair_rows ;
count = 2 ;
tagLen3 = 4 ;
do {
count -= 1 ;
n = 2 ;
pPrim3 = var_s4 + 0xE ;
loop_6 : M2C_FIELD ( pPrim3 , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( pPrim3 , u8 * , - 0xB ) = tagLen3 ;
M2C_FIELD ( pPrim3 , u8 * , - 0xA ) = 0x80 ;
M2C_FIELD ( pPrim3 , u8 * , - 9 ) = 0x80 ;
M2C_FIELD ( pPrim3 , u8 * , - 8 ) = 0x80 ;
M2C_FIELD ( pPrim3 , u8 * , - 2 ) = ( ( count + 2 ) * 14 ) ;
M2C_FIELD ( pPrim3 , u8 * , - 1 ) = 0xC ;
M2C_FIELD ( pPrim3 , u16 * , 2 ) = 0xC ;
M2C_FIELD ( pPrim3 , u16 * , 4 ) = 0xD ;
M2C_FIELD ( pPrim3 , u16 * , 0 ) = computeClut ( 0x100 , 0x1EC ) ;
pPrim3 += 0x14 ;
n -= 1 ;
var_s4 += 0x14 ;
if ( n != 0 ) {
goto loop_6 ;
}
}
while ( count != 0 ) ;
( * ( u16 * ) & D_800D5C04 ) = 0x19 ;
( * ( u16 * ) & D_800D5C06 ) = 0x1E ;
}
