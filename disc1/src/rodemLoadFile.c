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

s32 CdRead(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 addInventoryItem(u32 arg0, u32 arg1, s32 arg2);
extern u16 gItemDataSectorLo;
extern u8 gItemDataSectorHi;
extern u8 gCdFsumTable[];
extern s32 gRodemBufPtr[];
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
extern char D_80011544[];

/**
 * Loads one Rodem file entry: reads the 3-byte command at pSce+0x1C, fills the CD descriptor (sector
 * count 0xAA, size 0x3000, computed sector and checksum) and issues the CD read into the Rodem buffer,
 * then advances the command pointer past the entry. Returns 1.
 */
s32 rodemLoadFile(void *pSce) {
    u32 fileId;

    fileId = M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 1);
    Cd_file_no = 0xAA;
    Cd_Fsize = 0x3000;
    Cd_Fsector = (gItemDataSectorHi << 0x10) + gItemDataSectorLo + fileId * 6;
    Cd_Fsum = gCdFsumTable[fileId];
    CdRead(0xAA, gRodemBufPtr[0], 2, (s32)D_80011544);
    addInventoryItem(fileId, M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 2), gRodemBufPtr[0] + 0x21A0);
    M2C_FIELD(pSce, u8 **, 0x1C) = M2C_FIELD(pSce, u8 **, 0x1C) + 3;
    return 1;
}
