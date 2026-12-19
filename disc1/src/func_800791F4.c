/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_800792EC();
void func_80086084();
s32 spuInitHardware();
s32 func_80078FAC();
extern s32 spuTransferLock;
extern s32 gSpuKeyOnMirror;
extern s32 D_800AB288;
extern s32 D_800AB28C;
extern s32 D_800AB290;
extern s32 revWorkAreaStart;
extern s32 D_800AB29C;
extern s16 D_800AB2A0;
extern s16 D_800AB2A2;
extern s32 D_800AB2A4;
extern s32 D_800AB2A8;
extern s32 gSpuKeyOnDeferred;
extern s32 gSpuKeyPendingFlag;
extern s16 D_800AB2E2;
extern s32 gSpuKeyMode;
extern s32 D_800AB6EC;
extern s32 D_800AB6F0;
extern s32 D_800AB6F4;
extern s32 revWorkAreaStartTbl;

void func_800791F4(s32 arg0) {
    char *var_v0;
    s32 var_v1;
    u16 val;

    func_80086084();
    spuInitHardware(arg0);
    val = 0xC000;
    if (arg0 == 0) {
        var_v1 = 0x17;
        var_v0 = &D_800AB2E2;
        do {
            *(u16 *)var_v0 = val;
            var_v0 -= 2;
        } while (--var_v1 >= 0);
    }
    func_800792EC();
    D_800AB28C = 0;
    D_800AB290 = 0;
    D_800AB29C = 0;
    D_800AB2A0 = 0;
    D_800AB2A2 = 0;
    D_800AB2A4 = 0;
    revWorkAreaStart = revWorkAreaStartTbl;
    D_800AB2A8 = 0;
    func_80078FAC(0xD1, revWorkAreaStartTbl, 0);
    D_800AB6EC = 0;
    D_800AB6F0 = 0;
    D_800AB6F4 = 0;
    D_800AB288 = 0;
    spuTransferLock = 0;
    gSpuKeyOnMirror = 0;
    gSpuKeyPendingFlag = 0;
    gSpuKeyOnDeferred = 0;
    gSpuKeyMode = 0;
}
