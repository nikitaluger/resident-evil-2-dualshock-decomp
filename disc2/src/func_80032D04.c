/* identical to func_80032CE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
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

extern u8 D_800D7628[];
extern u8 D_800D7590[];
extern u16 *D_800D75F4;
extern u8 D_800A2128[];
extern u8 D_800A212C[];
extern u8 D_800A213E[];
extern u8 D_800A2144[];
extern u8 D_8009885C[];
extern u8 D_800D8C90[];
extern u8 D_800D5B38[];
extern u8 D_800D5B39;
extern u16 D_800D41F0;
extern u32 *D_800E8938;
extern s32 func_80033268;
void func_8003338C(void);
void func_80086B44(u32 *arg0, s32 arg1);
void func_80088BBC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
u8 *func_8008BEF4(u32 arg0, u8 *arg1);
void func_8008A338(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_8008C704(u8 *arg0, s32 arg1);
s32 func_80088D38(s32 *arg0, void **arg1);
s32 func_80085E58(s32 arg0);
void func_80094828(s32 arg0);
void func_80094ACC(u32 arg0);
void func_80094FBC(u32 *arg0, u32 arg1);
void func_80088C44(u32 *arg0);

typedef struct {
    u32 m0;
    u32 m4;
    u32 m8;
    u16 mC;
    char padE[0x3];
    u8 m11;
    char pad12[0xA];
    s32 m1C;
} Rec_func_80032CE8_pWork;
typedef struct {
    char pad0[0x6];
    u16 m6;
    char pad8[0x44];
    u16 m4C;
    char pad4E[0x6];
    u16 m54;
    char pad56[0x2];
    u16 m58;
    u16 m5A;
} Rec_func_80032CE8_pDisp;
typedef struct {
    u16 m0;
    u16 m2;
    u16 m4;
} Rec_func_80032CE8_D_800D763C;
typedef struct {
    char pad0[0x4];
    u16 m4;
    u8 m6;
} Rec_func_80032CE8_pFpos;
typedef struct {
    u8 m0;
} Rec_func_80032CE8_pChannel;
typedef struct {
    char pad0[0x8];
    u16 m8;
    char padA[0x6];
    u16 m10;
    u16 m12;
} Rec_func_80032CE8_pRead_header;

u32 func_80032D04(u32 arg0) {
    s8 *pWork = (s8 *)D_800D7628;
    s8 *pDisp = (s8 *)D_800D7590;
    u8 *pRead_header;
    u32 *pBs_buff;
    u32 Time_out;
    u32 Sector;
    u8 *pFpos;
    u32 Start;
    u8 Param[4];
    u8 *pLoc;
    u8 *pChannel;

    (((Rec_func_80032CE8_pWork *) pWork)->mC) = M2C_FIELD(D_800A212C + (arg0 << 5), u16 *, 0);
    (((Rec_func_80032CE8_pWork *) pWork)->m11) = 0;
    (((Rec_func_80032CE8_pWork *) pWork)->m0) = (u32)D_800E8938 + 4 + 0xB000;
    if (((((Rec_func_80032CE8_pDisp *) pDisp)->m5A) & 0x100) != 0) {
        (((Rec_func_80032CE8_pWork *) pWork)->m4) = (((Rec_func_80032CE8_pWork *) pWork)->m0) + M2C_FIELD(D_800A213E + (arg0 << 5), u16 *, 0);
    } else {
        (((Rec_func_80032CE8_pWork *) pWork)->m4) = (((Rec_func_80032CE8_pWork *) pWork)->m0);
    }
    (((Rec_func_80032CE8_pWork *) pWork)->m8) = (((Rec_func_80032CE8_pWork *) pWork)->m4) + M2C_FIELD(D_800A213E + (arg0 << 5), u16 *, 0);
    (((Rec_func_80032CE8_D_800D763C *) D_800D75F4)->m2) = 0;
    (((Rec_func_80032CE8_D_800D763C *) D_800D75F4)->m0) = 0;

    func_8003338C();
    func_80086B44(D_800E8938 + 1, 0x16);
    func_80088BBC(1, 0, 0xFFFFFFF, 0, 0);

    Sector = M2C_FIELD(D_800A2144 + (arg0 << 5), u16 *, 0);
    pFpos = D_8009885C + M2C_FIELD(D_800A2128 + (arg0 << 5), u32 *, 0) * 8;
    Start = ((u32)(((Rec_func_80032CE8_pFpos *) pFpos)->m6) << 16) + (((Rec_func_80032CE8_pFpos *) pFpos)->m4);
    if (Sector != 0) {
        Start += Sector * 5;
    }
    (((Rec_func_80032CE8_pWork *) pWork)->m1C) = (s32)Start;
    pLoc = D_800D8C90;
    func_8008BEF4(Start, pLoc);

    pChannel = D_800D5B38;
    D_800D5B39 = 1;
    (((Rec_func_80032CE8_pChannel *) pChannel)->m0) = 1;
    Param[0] = 0xA8;
    func_8008A338(9, (u8 *)0, 0, -1);
    func_8008A338(0xE, Param, 0, -1);
    func_8008A338(0xD, pChannel, 0, -1);
    func_8008C704(pLoc, 0x1C8);

    for (Time_out = 0; func_80088D38((s32 *)&pBs_buff, (void **)&pRead_header) != 0;) {
        func_80085E58(0);
        if (++Time_out >= 0xB5) {
            return 1;
        }
    }

    func_80094828(0);
    func_80094ACC((u32)&func_80033268);
    func_80094FBC(pBs_buff, M2C_FIELD(pWork, u32 *, (((Rec_func_80032CE8_pWork *) pWork)->m11) * 4));

    (((Rec_func_80032CE8_pDisp *) pDisp)->m6) = (((Rec_func_80032CE8_D_800D763C *) D_800D75F4)->m4) = ((((Rec_func_80032CE8_pRead_header *) pRead_header)->m12) + 8) & 0xFFF0;
    (((Rec_func_80032CE8_pDisp *) pDisp)->m54) = (((Rec_func_80032CE8_D_800D763C *) D_800D75F4)->m4) * ((D_800D41F0 == 1) ? 12 : 8);
    (((Rec_func_80032CE8_pDisp *) pDisp)->m4C) = ((((Rec_func_80032CE8_pRead_header *) pRead_header)->m10) != 320) ? 0x30 : 0;
    (((Rec_func_80032CE8_pDisp *) pDisp)->m58) = ((u32)(((Rec_func_80032CE8_pRead_header *) pRead_header)->m10) + 8) >> 4;
    (((Rec_func_80032CE8_D_800D763C *) D_800D75F4)->m0) = (((Rec_func_80032CE8_D_800D763C *) D_800D75F4)->m2) = (((Rec_func_80032CE8_pRead_header *) pRead_header)->m8);
    func_80088C44(pBs_buff);
    return 0;
}
