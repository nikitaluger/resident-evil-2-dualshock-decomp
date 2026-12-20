extern u8 D_800D5300[];
extern s32 gStatusFlags[];
extern u8 D_8009A414;
s32 initDsSystem(void);
void func_8008C0C0(s32 arg0);
void setDsEventHook(s32 arg0);
void setDsCommandHook(s32 arg0);
s32 dsCQEnqueue(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_80013A7C(s32 arg0);

void func_800128C4(void) {
    u32 i;
    u8 *pCd;

    pCd = D_800D5300;
    for (i = 12; i != 0;) {
        i--;
        (pCd + i)[0x85C] = 0;
        *(u16 *)(pCd + 0x868 + i * 2) = 0;
    }
    while (initDsSystem() == 0) {
    }
    gStatusFlags[0] &= ~0x20;
    func_8008C0C0(0);
    setDsEventHook(0);
    setDsCommandHook(0);
    while (dsCQEnqueue(0xE, &D_8009A414, 0, -1) == 0) {
    }
    pCd[0] = 0;
    pCd[1] = 0;
    pCd[0x34] = 0;
    *(s32 *)(pCd + 0x850) = 0x78;
    func_80013A7C(1);
}
