/* adapted from similar verified C in func_80190118 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

s32 func_800129B4();
s32 func_80039498();
s32 func_800395D4();
extern s32 D_800CFB2C;
extern s32 D_800CFB90;
extern s32 D_800CFB94[];
extern s8 D_800CFBAA;
extern void *D_800CFD64;
extern u16 D_800D47D8;
extern s32 D_801934BC;

typedef struct {
    char pad0[0x1B4];
    s16 m1B4;
    s16 m1B6;
    s16 m1B8;
    s16 m1BA;
    char pad1BC[0x2C];
    s8 m1E8;
    s8 m1E9;
    s16 m1EA;
    u16 m1EC;
} Rec_func_80190118_func_801936BC;
extern Rec_func_80190118_func_801936BC D_801936BC;
typedef struct {
    char pad0[0x8];
    u8 m8;
    char pad9[0x105];
    u16 m10E;
} Rec_func_80190118_pEnem;

void func_80190118(void) {
    u32 sys_flg;
    u8 Enem_id;
    s8 Id_ctr;
    u8 *pEnem;

    D_801936BC.m1BA = 0x400;
    D_801936BC.m1B4 = 0;
    D_801936BC.m1B8 = 0;
    D_801936BC.m1E8 = 0;
    D_801936BC.m1EA = 0;
    D_801936BC.m1E9 = 0;
    Id_ctr = 14;

    if ((D_800CFB2C & 0x100) != 0) {
        pEnem = (u8 *)D_800CFD64;
        Enem_id = (((Rec_func_80190118_pEnem *) pEnem)->m8);
        if ((Enem_id == 52) && (((((Rec_func_80190118_pEnem *) pEnem)->m10E) & 1) == 0)) {
            Id_ctr = 15;
        } else if (Enem_id < 32) {
            Id_ctr = 1;
        } else {
            if (Enem_id == 57) {
                Enem_id = 46;
            }
            while (M2C_FIELD(&D_801936BC, u8 *, 8 + Id_ctr) != Enem_id) {
                if (Id_ctr <= 0) {
                    break;
                }
                Id_ctr--;
            }
        }
        D_801936BC.m1EC = M2C_FIELD(&D_801934BC, u16 *, 0x44 + Id_ctr * 2);
    }

    (*(s32 *)((0 << 2) + (u8 *)D_800CFB94)) |= 0x02000000;
    D_800CFB90 |= 0x140;
    D_800CFBAA = (s8)D_800D47D8;
    if ((D_800CFB2C & 4) != 0) {
        func_800129B4(1, 0);
        D_800CFB90 |= 0x20;
        func_80039498(5, 5);
        func_80039498(5, 0xF);
        func_80039498(0xA, 0x19);
        func_800395D4(40, 200, 250, 5);
    } else {
        D_800CFB90 &= ~0x8000000;
    }

    sys_flg = D_800CFB2C;
    if ((sys_flg & 0x800) != 0) {
        if ((sys_flg & 0x100) != 0) {
            D_801936BC.m1B6++;
        } else {
            D_801936BC.m1B6 += 2;
        }
    } else {
        D_801936BC.m1B6 += 2;
    }
}
