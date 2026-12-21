/** Iterates through moji character records in a message work buffer, calling drawMojiChars or buildMojiSprites for each record based on its flag bit, until the end pointer is reached. */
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

s16 *drawMojiChars(s16 *arg0, s32 arg1, s32 *arg2);
s16 *buildMojiSprites(s16 *arg0, s32 arg1, s32 *arg2);

void renderMojiRecords(s32 *work) {
    u32 endLimit;
    s16 *recStart;
    s16 *rec;
    u32 endCur;
    s32 packed;

    endLimit = *(u32 *)((u8 *)work + 0x5C88);
    recStart = (s16 *)((u8 *)work + 0x5988);
    if (endLimit != (u32)recStart) {
        rec = recStart;
        endCur = endLimit;
        do {
            packed = *rec++;
            packed += *rec++ << 0x10;
            if ((*(u16 *)rec & 0x200) != 0) {
                rec = buildMojiSprites(rec, packed, work);
            } else {
                rec = drawMojiChars(rec, packed, work);
            }
        } while ((u32)rec < endCur);
    }
}
