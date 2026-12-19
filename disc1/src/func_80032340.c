extern u8 D_800D7680[];
extern s32 gSystemFlg;
extern void *D_800A23AC[];
typedef struct { u16 f0; u8 pad2[11]; u8 fD; u8 padE[0x98 - 0xE]; } Efb40;
extern Efb40 D_800DFB40[];

void func_80032340(void) {
    u8 *p7680;
    u8 *pCFB74;
    void **pTable;

    p7680 = D_800D7680;
    pTable = D_800A23AC;
    pCFB74 = (u8 *)&gSystemFlg;
    do {
        ((void (*)(void))pTable[*p7680])();
        if (*(s32 *)pCFB74 & 0x8000) {
            D_800DFB40[*(u8 *)(pCFB74 - 0x1594) ^ 1].fD = *(u16 *)(pCFB74 + 0x46C4);
            D_800DFB40[*(u8 *)(pCFB74 - 0x1594) ^ 1].f0 = *(u16 *)(p7680 + 2);
        }
        if (*(u16 *)(p7680 + 8) != 0) {
            *(u8 *)(pCFB74 - 0x1594) ^= 1;
        }
    } while (*p7680 < 2);
}
