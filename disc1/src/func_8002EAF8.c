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

void func_8002EC70(void *); /* matched callee */
M2C_UNK setupEntityPartsMatrices(void *, s32, s32, void *);    /* extern */
M2C_UNK copyAidaMirrorParts(void *);                      /* extern */
s32 checkMirrorCutPlane(s32, u8, s32);                    /* extern */
extern void *pRoom;
extern u8 gMirrorFlag;
extern s16 gCutNo;

typedef struct { s32 w[8]; } Blk32;
extern Blk32 GsWSMATRIX;
extern Blk32 gMirrorWsMatrix;

void func_8002EAF8(void *arg0) {
    volatile s32 m[8];
    Blk32 saved;
    s32 temp_s1;
    volatile s32 M_cut[8];

    if ((gMirrorFlag == 2) || (checkMirrorCutPlane(M2C_FIELD(pRoom, s32 *, 0x24) + (gCutNo << 5), gMirrorFlag, arg0 + 0x38) & 0xFF)) {
        copyAidaMirrorParts(arg0);
        temp_s1 = M2C_FIELD(arg0, s32 *, 0x198);
        M2C_FIELD(arg0, s32 *, 0x198) = (s32) M2C_FIELD(arg0, s32 *, 0x1A4);
        saved = GsWSMATRIX;
        GsWSMATRIX = gMirrorWsMatrix;
        func_8002EC70(arg0);
        setupEntityPartsMatrices(arg0, M2C_FIELD(arg0, s32 *, 0x198), M2C_FIELD(arg0, s32 *, 0), arg0 + 0x38);
        GsWSMATRIX = saved;
        M2C_FIELD(arg0, s32 *, 0x198) = temp_s1;
    }
}
