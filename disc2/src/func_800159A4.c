/* identical to func_800159A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x38];
    s32 Pos_x;
    u8 pad3C[4];
    s32 Pos_z;
} ENEMY_WORK;

s32 func_800154AC(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
u32 func_8008D2AC(u32 arg0);
void func_8008E1AC(SVECTOR *arg0, MATRIX *arg1);
void func_8008DB5C(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2);
void func_8008D67C(MATRIX *arg0, MATRIX *arg1, MATRIX *arg2);

u32 func_800159A4(ENEMY_WORK *pEm, VECTOR *pTa, s32 Han, VECTOR *pAi) {
    s32 Dir;
    u32 x;
    u32 z;
    u32 L;
    SVECTOR Sv;
    MATRIX M;
    MATRIX M1;
    SVECTOR Sck0;
    SVECTOR Sck1;
    SVECTOR Tp0;
    SVECTOR Tp1;
    SVECTOR Tp2;

    Dir = (s16)func_800154AC((s16)pEm->Pos_x, (s16)pEm->Pos_z, (s16)pAi->vx, (s16)pAi->vz);
    x = pEm->Pos_x - pAi->vx;
    z = pEm->Pos_z - pAi->vz;
    L = func_8008D2AC(x * x + z * z);

    *(s32 *)&Sv = Dir << 16;
    Sv.vz = 0;
    func_8008E1AC(&Sv, &M);

    *(s32 *)&Sv = L;
    func_8008DB5C(&M, &Sv, &Sck0);

    *(s32 *)&Sv = 0;
    Sv.vz = Han;
    func_8008DB5C(&M, &Sv, &Sck1);

    *(s32 *)&Tp0 = pTa->vx - (pEm->Pos_x + Sck1.vx);
    Tp0.vz = pTa->vz - (Sck1.vz + pEm->Pos_z);
    *(s32 *)&Tp1 = pTa->vx - (pEm->Pos_x - Sck1.vx);
    Tp1.vz = pTa->vz - (pEm->Pos_z - Sck1.vz);
    *(s32 *)&Tp2 = pTa->vx - (Tp0.vx + Sck0.vx);
    Tp2.vz = pTa->vz - (Tp0.vz + Sck0.vz);

    *(s32 *)&M.m[0][0] = Sck0.vx;
    M.m[0][2] = Sck0.vz;
    M.m[1][0] = Sck1.vx;
    *(s32 *)&M.m[1][1] = (u16)Sck1.vz << 16;

    M1.m[0][0] = Tp0.vx;
    M1.m[0][1] = Tp2.vx;
    *(s32 *)&M1.m[0][2] = Tp1.vx;
    *(s32 *)&M1.m[1][1] = 0;
    M1.m[2][0] = Tp0.vz;
    M1.m[2][1] = Tp2.vz;
    M1.m[2][2] = Tp1.vz;

    func_8008D67C(&M, &M1, &M);

    if ((M.m[0][0] & 0x8000) != (M.m[0][1] & 0x8000)
     && (M.m[1][0] & 0x8000) != (M.m[1][2] & 0x8000)) {
        return 1;
    }
    return 0;
}
