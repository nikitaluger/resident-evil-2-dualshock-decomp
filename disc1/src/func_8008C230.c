typedef struct {
    u8 b[4];
} U4;

extern s32 gDsReadBlockSize;
extern s32 gDsReadPtr;
extern s32 gDsReadBlockCount;
extern s32 gDsReadMode;
extern s32 D_800AD318;
extern s32 gDsReadStartTick;
extern s32 D_800AD324;

extern void (*func_8008C340)(void);
extern void (*func_8008C534)(void);

void *func_8008C0D8(s32 arg0);
s32 DsQueueCommandForPos(s32 arg0, U4 *arg1, s32 arg2, void *arg3, s32 arg4);
s32 func_80085EA0(s32 arg0);
s32 func_8008CCA0(void *arg0);

s32 func_8008C230(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    U4 sp18;
    s32 temp_s0;

    if (D_800AD324 == 1) {
        return 0;
    }
    gDsReadBlockSize = 0x200;
    gDsReadPtr = arg2;
    gDsReadBlockCount = arg1;
    if (arg0 == NULL) {
        sp18 = *(U4 *)func_8008C0D8(0);
        arg3 |= 0x20;
    } else {
        sp18 = *(U4 *)arg0;
        arg3 |= 0x20;
    }
    temp_s0 = DsQueueCommandForPos(arg3 & 0xFF, &sp18, 6, &func_8008C340, -1);
    gDsReadStartTick = func_80085EA0(-1);
    if (gDsReadMode & 1) {
        D_800AD318 = func_8008CCA0(&func_8008C534);
    }
    D_800AD324 = 1;
    return temp_s0;
}
