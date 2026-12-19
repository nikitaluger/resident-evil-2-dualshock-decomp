struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *D_800CFE18;
extern s32 gStopFlags;
extern void *D_800A83B8[];
extern void *D_800A82DC[];
void updateEnemyAimPos(u8 *arg0);
void updateEnemyNeckAim(u8 *arg0, s16 arg1);
void func_80035530(u8 *arg0);
void func_8003567C(u8 *arg0, s32 arg1);

void func_8005CFC8(register u8 *pEm) {
    u32 stop_mask;
    u32 flg;
    u32 Tv0[4];
    struct SVECTOR Sv0;

    (void)Tv0;
    (void)Sv0;
    updateEnemyAimPos(pEm);
    if (pEm == D_800CFE18) {
        flg = gStopFlags;
        stop_mask = 0x40000000;
    } else {
        flg = gStopFlags;
        stop_mask = 0x20000000;
    }
    if ((flg & stop_mask) == 0) {
        ((void (*)(u8 *, s32, s32))D_800A83B8[pEm[4]])(pEm, *(s32 *)(pEm + 0x108), *(s32 *)(pEm + 0x17C));
        updateEnemyNeckAim(pEm, *(s16 *)(pEm + 0x76));
        ((void (*)(u8 *))D_800A82DC[pEm[8]])(pEm);
        func_80035530(pEm);
        if ((pEm[8] == 0x45) || (pEm[8] == 0x4F)) {
            func_8003567C(pEm, 0x800);
        } else {
            func_8003567C(pEm, 0x1000);
        }
    }
}
