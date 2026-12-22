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

typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Be_flg;
    unsigned char pad1;
    unsigned char Fcut;
    unsigned char pad3[0x11];
} VCUT;

typedef struct {
    unsigned char pad[0x28];
    VCUT *pVcut;
} ROOM;

extern ROOM *gRoomWork;

int sceSetCutFlag(SCE_TASK *pSce) {
    unsigned int cutId;
    unsigned int beFlg;
    VCUT *pCut;

    pCut = gRoomWork->pVcut;
    cutId = pSce->Data[1];
    while (pCut->Fcut != cutId) {
        pCut++;
    }
    cutId = pSce->Data[2];
    beFlg = pSce->Data[3];
    pCut += cutId;
    pCut->Be_flg = beFlg;
    pSce->Data += 4;
    return 1;
}
