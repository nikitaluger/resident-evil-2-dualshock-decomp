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
s32 getClut ( ) ;
extern char D_800AA146 [ ] ;
extern char File_tag_bk [ ] ;
extern s8 gStatusSelBook ;
extern s8 gStatusSelFile ;
extern s16 gStatusFilePosX ;
extern s16 gStatusFilePosY ;
/**
 * Sets up the SPRT primitives for the file-view page navigation: for both double-buffer copies it
 * fills the page-sheet sprite (sized from the selected file's entry in D_800AA146), the page-edge
 * sprite and the two page-number digits, then resets the page sprite position to (25, 30).
 */
void initFilePagePrims ( void ) {
s32 size ;
s32 remainH ;
s32 count ;
s32 count2 ;
s32 var_s4 ;
s32 tagLen ;
s8 var_s3 ;
u16 fileSize ;
void * prim ;
void * prim2 ;
void * prim3 ;
int __repair_constant ;
s32 tagLen2 ;
s32 tagLen3 ;
count = 2 ;
tagLen = 4 ;
var_s4 = 0x80 ;
prim = ( void * ) 0x8019C10E ;
size = * ( File_tag_bk + ( ( gStatusSelBook * 8 ) + gStatusSelFile ) ) ;
fileSize = * ( u16 * ) ( D_800AA146 + ( size * 4 ) ) ;
size = 0x100 ;
remainH = size - fileSize ;
__repair_rows_ : {
M2C_FIELD ( prim , u8 * , - 0xB ) = tagLen ;
M2C_FIELD ( prim , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( prim , u8 * , - 0xA ) = var_s4 ;
M2C_FIELD ( prim , u8 * , - 9 ) = var_s4 ;
M2C_FIELD ( prim , u8 * , - 8 ) = var_s4 ;
M2C_FIELD ( prim , u8 * , - 2 ) = 0 ;
M2C_FIELD ( prim , u8 * , - 1 ) = 0 ;
M2C_FIELD ( prim , u16 * , 2 ) = size ;
M2C_FIELD ( prim , u16 * , 4 ) = remainH ;
M2C_FIELD ( prim , u16 * , 0 ) = getClut ( 0 , 0x1EA ) ;
do {
prim += 0x14 ;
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
size = 0x80 ;
prim2 = ( void * ) 0x8019C136 ;
__repair_rows : {
s8 temp ;
M2C_FIELD ( prim2 , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( prim2 , u8 * , - 0xB ) = tagLen2 ;
M2C_FIELD ( prim2 , u8 * , - 0xA ) = size ;
M2C_FIELD ( prim2 , u8 * , - 9 ) = size ;
M2C_FIELD ( prim2 , u8 * , - 8 ) = size ;
M2C_FIELD ( prim2 , u8 * , - 2 ) = 0 ;
M2C_FIELD ( prim2 , u8 * , - 1 ) = ( ( s8 ) - ( s8 ) fileSize ) ;
M2C_FIELD ( prim2 , u16 * , 2 ) = size ;
M2C_FIELD ( prim2 , u16 * , 4 ) = fileSize ;
M2C_FIELD ( prim2 , u16 * , 0 ) = getClut ( 0 , 0x1E9 ) ;
prim2 += 0x14 ;
var_s4 += 0x14 ;
count2 -= 1 ;
}
if ( count2 != 0 ) goto __repair_rows ;
count = 2 ;
tagLen3 = 4 ;
do {
count -= 1 ;
size = 2 ;
prim3 = var_s4 + 0xE ;
loop_6 : M2C_FIELD ( prim3 , u8 * , - 7 ) = 0x66 ;
M2C_FIELD ( prim3 , u8 * , - 0xB ) = tagLen3 ;
M2C_FIELD ( prim3 , u8 * , - 0xA ) = 0x80 ;
M2C_FIELD ( prim3 , u8 * , - 9 ) = 0x80 ;
M2C_FIELD ( prim3 , u8 * , - 8 ) = 0x80 ;
M2C_FIELD ( prim3 , u8 * , - 2 ) = ( ( count + 2 ) * 14 ) ;
M2C_FIELD ( prim3 , u8 * , - 1 ) = 0xC ;
M2C_FIELD ( prim3 , u16 * , 2 ) = 0xC ;
M2C_FIELD ( prim3 , u16 * , 4 ) = 0xD ;
M2C_FIELD ( prim3 , u16 * , 0 ) = getClut ( 0x100 , 0x1EC ) ;
prim3 += 0x14 ;
size -= 1 ;
var_s4 += 0x14 ;
if ( size != 0 ) {
goto loop_6 ;
}
}
while ( count != 0 ) ;
( * ( u16 * ) & gStatusFilePosX ) = 0x19 ;
( * ( u16 * ) & gStatusFilePosY ) = 0x1E ;
}
