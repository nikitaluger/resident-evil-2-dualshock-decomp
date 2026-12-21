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

s32 buildVertexArrays(); /* extern */

extern S19628Arg2Ctx gAidaJhHead01;
extern S19628Arg2Ctx gAidaJhHead12;
extern S19628Arg2Ctx gAidaJhHead15;
extern S19628Arg2Ctx gAidaJhHead09;
extern S19628Arg2Ctx gAidaJhHead0C;

/**
 * Builds the five head-part vertex arrays (parts 01, 12, 15, 09 and 0C) of the
 * Aida head model into the vertex buffer: each buildVertexArrays call takes the
 * part header for counts and offsets and the work's part array at 0x198 as the
 * vertex source, and carves its arrays starting where the previous call ended.
 */
void buildHeadParts(SceWorkView *work, u8 *buffer) {
    u8 *end;

    end = buildVertexArrays(work, work->pSinParts, &gAidaJhHead01, buffer);
    end = buildVertexArrays(work, work->pSinParts, &gAidaJhHead12, end);
    end = buildVertexArrays(work, work->pSinParts, &gAidaJhHead15, end);
    end = buildVertexArrays(work, work->pSinParts, &gAidaJhHead09, end);
    end = buildVertexArrays(work, work->pSinParts, &gAidaJhHead0C, end);
}
