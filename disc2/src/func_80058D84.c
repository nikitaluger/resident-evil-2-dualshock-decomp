/* identical to func_80058DAC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned int Be_flg;
    unsigned int Routine_word;
    unsigned char Id;
    unsigned char pad9[0x10E - 9];
    unsigned short Type;
    unsigned char pad110[0x156 - 0x110];
    short Life;
    unsigned char pad158[0x162 - 0x158];
    short Max_life;
    unsigned char pad164[0x1B8 - 0x164];
    void *pEnemy_neck;
    unsigned char pad1BC[4];
    unsigned char Neck_flg;
    unsigned char pad1C1[0x21C - 0x1C1];
    unsigned short Free2_word;
} ENEMY_WORK;

extern unsigned short D_800D4B3C;
extern struct { int value; } D_800CFB90;
extern unsigned char D_800CFBB0;

int func_80058D84(SCE_TASK *pSce) {
    ENEMY_WORK *pEw;

    pEw = (ENEMY_WORK *) pSce->pWork;
    *(unsigned int *) &pEw->Routine_word = 0x1;
    pEw->pEnemy_neck = (void *) &D_800CFBB0;
    pEw->Neck_flg = 0;
    pEw->Type = (pEw->Type & 0xAFFF) | 0x400;
    D_800CFB90.value |= 0x10000000;
    pEw->Life = (short) D_800D4B3C;
    pEw->Max_life = 200;
    if ((pEw->Id == 0x45) || (pEw->Id == 0x4F)) {
        *(unsigned short *) &pEw->Free2_word &= 0xDFFF;
    }
    pSce->Data++;
    return 1;
}
