/* identical to func_80033674 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_8005B2BC(u8 arg0, s8 arg1);
void func_800769F8(void *arg0);
void func_8008FA38(void *arg0);
M2C_UNK func_800129B4(M2C_UNK arg0, M2C_UNK arg1);
M2C_UNK func_80012FB8(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK *arg3);
M2C_UNK func_8002959C(void *arg0, s32 arg1, s32 arg2, M2C_UNK arg3);
M2C_UNK func_8002BDA8(M2C_UNK arg0, M2C_UNK arg1);
M2C_UNK func_80034348();
M2C_UNK func_800345A8();
M2C_UNK func_800348EC();
M2C_UNK func_80034934();
M2C_UNK func_80034AA0();
s32 func_80085E58(M2C_UNK arg0);
extern char D_80010AF8[];
extern char D_80010B04[];
extern char D_80010B10[];
extern void *D_800CE2E8;
extern s32 D_800CE594;
extern s32 D_800CFB84;
extern s32 D_800CFB88;
extern s32 D_800CFB8C;
extern s32 D_800CFBA8;
extern void *D_800CFDCC;
extern s32 D_800D465C;
extern s32 D_800D4660;
extern s16 D_800D47D4[];
extern u8 D_800D4890;
extern s32 D_800D4BE0;
extern s32 D_800D4BE4;
extern s32 D_800D4BE8;
extern s8 D_800DCBD4;
extern s8 D_800DCBD5;
extern u8 D_800DCBD7;
extern s32 D_800DCBE0;
extern char D_800DCC30[];
extern u8 D_800DCC3C;
extern u8 D_800DCC3D;
extern s16 D_800DCC3E;
extern u8 D_800DCC44;
extern u8 D_800DCC45;
extern s16 D_800DCC46;
extern u8 D_800DCC4C;
extern u8 D_800DCC4D;
extern u8 D_800DCC54;
extern u8 D_800DCC55;
extern s16 D_800DCC58;
extern s32 D_800DCC34;
extern char D_800DCB98[];

void func_80033690(void) {
    s8 *pEm;
    u8 Stage_no;
    s8 *pEx;
    s16 *pStage;
    u32 temp_v0;
    M2C_UNK sndNo;
    M2C_UNK *pSnd;

    pEx = (s8 *)D_800DCB98;
    M2C_FIELD(pEx, u8 *, 0x3F) = 0;
    M2C_FIELD(pEx, s32 *, 0x48) = (D_800D465C - D_800D4660) + func_80085E58(-1) - D_800CE594;
    pEm = (s8 *)D_800CFDCC;
    D_800CE2E8 = pEm;

    if (D_800D4890 == 0xFF) {
        M2C_FIELD(pEx, u8 *, 0x3F) |= 0x40;
        M2C_FIELD(pEm, s32 *, 0x14C) = 0x70001;
        func_8002959C(pEm, M2C_FIELD(pEm, s32 *, 0x180), M2C_FIELD(pEm, s32 *, 0x184), 0x200);
        M2C_FIELD(pEx, s8 *, 0x3D) = 0x78;
        M2C_FIELD(pEx, u8 *, 0x3C) = 0x78;
        temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
        D_800D4BE8 = temp_v0;
        D_800CFB8C = temp_v0;
    } else {
        func_8005B2BC(0x5A, 0x10);
        if ((M2C_FIELD(pEx, u8 *, 0x3F) = (D_800D47D4[0] != 5)) != 0) {
            sndNo = 0x8C;
            pSnd = (M2C_UNK *)D_80010AF8;
            temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
            D_800D4BE4 = temp_v0;
            D_800CFB88 = temp_v0;
            func_80012FB8(sndNo, 0x80198000, 0, pSnd);
        } else {
            sndNo = 0x8D;
            pSnd = (M2C_UNK *)D_80010B04;
            temp_v0 = (M2C_FIELD(pEx, u32 *, 0x48) / 60) * 60;
            D_800D4BE0 = temp_v0;
            D_800CFB84 = temp_v0;
            func_80012FB8(sndNo, 0x80198000, 0, pSnd);
        }
        M2C_FIELD(pEm, s32 *, 0x14C) = 2;
        func_8002959C(pEm, M2C_FIELD(pEm, s32 *, 0x180), M2C_FIELD(pEm, s32 *, 0x184), 0x100);

        func_80012FB8(0xDC, 0x80190000, 0, (M2C_UNK *)D_80010B10);
        func_80034AA0();

        pStage = D_800D47D4;
        Stage_no = *(u8 *)pStage;
        *pStage = 7;
        func_800129B4(0, 0);
        *(u16 *)&D_800CFBA8 = 0x1F15;
        *pStage = Stage_no;
        func_800769F8((void *)0x80190000);
        func_8008FA38(D_800DCC30);

        D_800DCC3C = 0;
        D_800DCC3D = 0;
        D_800DCC44 = 0xD4;
        D_800DCC4D = 0x28;
        D_800DCC55 = 0x28;
        (*(u16 *)&D_800DCC46) = 0x95;
        (*(u16 *)&D_800DCC3E) = 0x7FC0;
        (*(u16 *)&D_800DCC58) = 0x36;
        D_800DCC45 = 0;
        D_800DCC4C = 0;
        D_800DCC54 = 0xD4;
        D_800DCC34 = 0x2E808080;
        M2C_FIELD(pEx, u8 *, 0x3D) = 0x3C;
        M2C_FIELD(pEx, u8 *, 0x3C) = 0x3C;
    }

    func_80034348();
    func_800348EC();
    func_800345A8();
    func_80034934();
    func_8002BDA8(1, 0);
}
