/* identical to func_80033B58 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 Be_flg;
    u8 pad4[0x34];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 pad3E[0x198 - 0x3E];
    void *pSin_parts_ptr;
    u8 pad19C[0x204 - 0x19C];
    void (*pTbefore_func)(void *);
    void (*pTafter_func)(void *);
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x3C];
    u8 cnt;
    u8 pad3D;
    u8 rno;
    u8 flg;
} DOOR_EX_WORK;

typedef struct {
    s16 X;
    s16 Y;
    u16 Idx;
    u16 Cnt;
} DOOR_LINE;

extern ENEMY_WORK *D_800CFDCC;
extern void *D_800CE2E8;
extern s32 D_800D4890;
extern DOOR_EX_WORK D_800DCB98;
extern DOOR_LINE D_800EAD38[];
extern u8 D_800CFB2C[];

void func_8002C1A0(s32, s32, s32, s32);
s32 func_80027160(ENEMY_WORK *, s32, u32, void *);
void func_80031FB0(s32);
void func_80034A20(void);
void func_800772EC(s32, u32);
void func_8002BDA8(s32, s32);
void func_8002C324(s32);

void func_80033B74(void) {
    ENEMY_WORK *pEm;
    DOOR_EX_WORK *pEx;
    u8 *pSys;

    pEx = &D_800DCB98;
    pEm = D_800CFDCC;
    D_800CE2E8 = pEm;
    while (pEx->cnt != 0) {
        if (pEx->cnt == 0xF) {
            func_8002C1A0(0x200, 0x800, 7, 3);
        }
        if (pEm->pTbefore_func != NULL) {
            pEm->pTbefore_func(pEm);
        }
        func_80027160(pEm, (s32) pEm->pSin_parts_ptr, pEm->Be_flg, &pEm->Pos_x);
        if (pEm->pTafter_func != NULL) {
            pEm->pTafter_func(pEm);
        }
        func_80031FB0(1);
        pEx->cnt--;
    }
    if ((pEx->flg & 0x40) != 0) {
        func_80034A20();
        pSys = (u8 *) &D_800CFB2C;
        *(s32 *) pSys &= ~0x02000000;
        func_800772EC((s32) (pSys + 0x4EB8), 0x3F);
        pEx->rno = 4;
        D_800D4890 ^= 0xFF;
        func_8002BDA8(2, 0);
    } else {
        D_800EAD38[0].X = 0x36;
        D_800EAD38[0].Y = 0x5F;
        D_800EAD38[0].Cnt = 0x15;
        D_800EAD38[1].X = 0x26;
        D_800EAD38[1].Y = 0x7B;
        D_800EAD38[0].Idx = 0;
        D_800EAD38[1].Idx = 0;
        D_800EAD38[1].Cnt = 0x1F;
        func_8002BDA8(1, 0);
    }
    func_8002C324(3);
}
