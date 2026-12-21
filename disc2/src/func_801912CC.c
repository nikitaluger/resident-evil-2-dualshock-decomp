/* identical to func_801912CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSysFlag[];
extern s32 gDiedemoCamera;
void stopAllSeqAndCloseVabs(s32 *);
void taskExit(void);
void func_801912CC(void) {
    s32 *p;
    s32 m1;
    s32 m2;
    s32 v;
    m1 = 0xFFEFFFFF;
    m2 = 0xBFFFFFFF;
    p = gSysFlag;
    *(s16 *)((u8 *)&gDiedemoCamera + 0x1B6) = 0;
    v = *p & ~0x100;
    v &= m1;
    v &= m2;
    *p = v;
    stopAllSeqAndCloseVabs(p);
    taskExit();
}
