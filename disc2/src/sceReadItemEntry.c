#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 cdReadSectors(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 invAddItem(u32 arg0, u32 arg1, s32 arg2);
extern u16 gSceItemDataBase;
extern u8 gSceItemDataBank;
extern u8 gSceItemChecksumTable[];
extern s32 gWorkAllocPtr[];
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
extern char gSceItemFileHeader[];

s32 sceReadItemEntry(void *pSce) {
    u32 itemId;

    itemId = M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 1);
    gCdReadFileNo = 0xAA;
    gCdReadSize = 0x3000;
    gCdReadPos = (gSceItemDataBank << 0x10) + gSceItemDataBase + itemId * 6;
    gCdReadCheck = gSceItemChecksumTable[itemId];
    cdReadSectors(0xAA, gWorkAllocPtr[0], 2, (s32)gSceItemFileHeader);
    invAddItem(itemId, M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 2), gWorkAllocPtr[0] + 0x21A0);
    M2C_FIELD(pSce, u8 **, 0x1C) = M2C_FIELD(pSce, u8 **, 0x1C) + 3;
    return 1;
}
