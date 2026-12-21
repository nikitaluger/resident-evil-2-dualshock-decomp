/* identical to func_80051C64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void soundEffect(s32 arg0, void *arg1);
extern u16 gAotMoveSpeed;
extern s16 gAotMoveStep;
extern void *g_pAotMoveWork;
extern u8 gGpuWork[];
extern s32 gStatusFlag;
extern s32 gSystemFlags;
extern u8 gAotWorkIndex;
extern u8 gAotCallbackState;
extern s8 gDoorDemoType;
extern s8 gDoorDemoFlag;
extern s32 gSavedSystemFlags;

typedef struct {
    char pad0[0x78];
    u16 m78;
} Unk80051C64;

/**
 * Per-frame AOT move callback (installed in gAotCallback): it slides the 0x78 offset of the AOT work
 * entry at g_pAotMoveWork down by an accelerating then decelerating speed, flips gAotMoveStep after
 * -0x18F, and when the speed runs out sets the finish flags, raises status bit 0x8000 and clears the
 * entry five frames later.
 */
void updateSceAotMove(void) {
    u16 speed;
    u16 nextSpeed;
    u16 frameCnt;
    Unk80051C64 *pWork;
    Unk80051C64 *__repair_phase_ptr;
    u8 *pGameWork;

    pGameWork = gGpuWork;
    switch (gAotCallbackState) {
    case 0:
        gAotMoveSpeed = 1;
        gAotMoveStep = 3;
        gSavedSystemFlags = gSystemFlags;
        gSystemFlags |= 0x7F000000;
        soundEffect(0x02150000, 0);
        gAotCallbackState = 1;
        g_pAotMoveWork = (gAotWorkIndex * 0x1F8) + 0x413C + pGameWork;
        /* fallthrough */
    case 1:
        pWork = (Unk80051C64 *)g_pAotMoveWork;
        pWork->m78 = pWork->m78 - gAotMoveSpeed;
        gAotMoveSpeed += *(u16 *)&gAotMoveStep;
        if ((s16)pWork->m78 < -0x18F) {
            s32 step;

            pGameWork[0x8062] = 2;
            step = gAotMoveStep;
            gAotMoveStep = -step;
        }
        break;

    case 2:
        __repair_phase_ptr = (Unk80051C64 *)g_pAotMoveWork;
        speed = gAotMoveSpeed;
        nextSpeed = speed + *(u16 *)&gAotMoveStep;
        gAotMoveSpeed = nextSpeed;
        __repair_phase_ptr->m78 = __repair_phase_ptr->m78 - speed;
        if ((nextSpeed << 16) <= 0) {
            gDoorDemoType = 1;
            gDoorDemoFlag = 1;
            gAotMoveSpeed = 0;
            gAotCallbackState = 3;
            gStatusFlag |= 0x8000;
            /* fallthrough */
        } else {
            break;
        }
    case 3:
        frameCnt = gAotMoveSpeed + 1;
        gAotMoveSpeed = frameCnt;
        if ((s16)frameCnt >= 5) {
            ((Unk80051C64 *)g_pAotMoveWork)->m78 = 0;
            pGameWork[0x8062] = 0;
            *(s32 *)(pGameWork + 0x82B4) = 0;
        }
        break;
    }
}
