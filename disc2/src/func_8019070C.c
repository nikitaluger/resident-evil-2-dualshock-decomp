/* adapted from similar verified C in func_8019070C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_8019070C;

typedef struct {
    s32 unk;
    Vec3_8019070C eye;
    Vec3_8019070C tgt;
} Work_8019070C;

typedef struct Cut_8019070C {
    s32 cnt;
    s32 dec;
    u16 f08;
    u16 step_a;
    u16 ang_a;
    u16 step_b;
    u16 ang_b;
    s16 f12;
    u16 pad14;
    s16 mode;
    s16 index;
    u16 pad1A;
} Cut_8019070C;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    Work_8019070C work;
    s32 f24;
    s32 cnt;
    u16 ang;
    u16 angStep;
    s32 dec;
    u8 flag;
    u8 f35;
    s16 f36;
    s32 f38;
    Cut_8019070C *modePtr;
} State_8019070C;

typedef struct {
    u8 pad0[8];
    u8 ids[15];
    u8 pad1[0x1B4 - 8 - 15];
    State_8019070C s;
} Global_8019070C;

typedef struct {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} EntPos_8019070C;

typedef struct Enemy_8019070C {
    u8 pad0[8];
    u8 id;
    u8 pad9[0x10E - 9];
    u16 flag;
    u8 pad110[0x198 - 0x110];
    s32 *base;
} Enemy_8019070C;

extern Global_8019070C D_801936BC;
extern s32 D_801934BC;
extern s32 *D_800CFD48;
extern Enemy_8019070C *D_800CFD64;
extern Enemy_8019070C *D_800CFDD0;
extern u16 D_800CFC26[];

s32 func_80015910(void *arg0, void *arg1);
void func_80190E44(void);
s32 func_80190AA4();
s32 func_80190D7C();
s32 func_80191328();

void func_8019070C(void) {
    EntPos_8019070C *pMx;
    u8 Enem_id;
    Cut_8019070C *pCut;
    s8 Id_ctr;

    D_801936BC.s.f04 = 0;
    D_801936BC.s.angStep = 0;
    Id_ctr = 14;

    Enem_id = D_800CFD64->id;
    if (Enem_id == 52) {
        if ((D_800CFD64->flag & 1) == 0) {
            Enem_id = 51;
        }
    }
    if (Enem_id == 57) {
        Enem_id = 46;
    }

    while (D_801936BC.ids[Id_ctr] != Enem_id && Id_ctr > 0) {
        Id_ctr--;
    }

    pCut = (Cut_8019070C *)((s8 *)&D_801934BC + 0x64 + Id_ctr * 0x1C);
    D_801936BC.s.modePtr = pCut;
    D_801936BC.s.cnt = pCut->cnt;
    D_801936BC.s.dec = pCut->dec;
    D_801936BC.s.ang = (*D_800CFC26) & 0xFFF;

    if (func_80015910((void *)((u8 *)D_800CFC26 - 0x76), D_800CFD64) != 0) {
        D_801936BC.s.ang += pCut->ang_a;
        D_801936BC.s.angStep = pCut->step_a;
    } else {
        D_801936BC.s.ang += pCut->ang_b;
        D_801936BC.s.angStep = pCut->step_b;
    }

    switch (pCut->mode) {
    case 0:
        if ((D_801936BC.s.flag & 1) == 0) {
            pMx = (EntPos_8019070C *)((s8 *)D_800CFD48 + pCut->index * 172 + 0x48);
        } else {
            pMx = (EntPos_8019070C *)((s8 *)D_800CFDD0->base + pCut->index * 172 + 0x48);
        }
        break;
    case 1:
        pMx = (EntPos_8019070C *)((s8 *)D_800CFD64->base + pCut->index * 172 + 0x48);
        break;
    default:
        break;
    }

    D_801936BC.s.work.eye.y = pMx->y + pCut->f12;
    D_801936BC.s.f00 = pCut->f08;
    D_801936BC.s.f36 = 0;
    D_801936BC.s.work.tgt.x = pMx->x;
    D_801936BC.s.work.tgt.z = pMx->z;
    D_801936BC.s.work.tgt.y = pMx->y - 300;

    func_80190E44();
    func_80190AA4();
    func_80190D7C();
    func_80191328();
}
