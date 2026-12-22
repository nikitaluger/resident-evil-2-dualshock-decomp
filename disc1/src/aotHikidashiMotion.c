extern void stageSoundEffect(s32 arg0, void *arg1);
extern u16 gHikidashiSpringVel;
extern s16 gHikidashiSpringAccel;
extern void *gHikidashiModel;
extern u8 gGame[];
extern s32 gGameStatusFlags;
extern s32 gStopFlags;
extern u8 gHikidashiObjNo;
extern u8 gBackFuncRtn;
extern s8 St_type;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;

typedef struct {
    char pad0[0x78];
    u16 m78;
} Unk80051C64;

/**
 * Front-function for the AOT drawer (Hikidashi) sequence, installed by aotHikidashiStart. It runs a
 * four-phase spring animation of the s16 at Ob_model[slot]+0x78 (velocity 1, acceleration 3, bounce at
 * -0x18F), playing a sound and masking the stop flags on entry, then sets the status-screen and
 * door-demo flags and finally restores the model and front-function state.
 */
void aotHikidashiMotion(void) {
    u16 oldVel;
    u16 newVel;
    u16 holdCount;
    Unk80051C64 *pModel;
    Unk80051C64 *__repair_phase_ptr;
    u8 *pGame;

    pGame = gGame;
    switch (gBackFuncRtn) {
    case 0:
        gHikidashiSpringVel = 1;
        gHikidashiSpringAccel = 3;
        gStopFlagsBak = gStopFlags;
        gStopFlags |= 0x7F000000;
        stageSoundEffect(0x02150000, 0);
        gBackFuncRtn = 1;
        gHikidashiModel = (gHikidashiObjNo * 0x1F8) + 0x413C + pGame;
        /* fallthrough */
    case 1:
        pModel = (Unk80051C64 *)gHikidashiModel;
        pModel->m78 = pModel->m78 - gHikidashiSpringVel;
        gHikidashiSpringVel += *(u16 *)&gHikidashiSpringAccel;
        if ((s16)pModel->m78 < -0x18F) {
            s32 tmp;

            pGame[0x8062] = 2;
            tmp = gHikidashiSpringAccel;
            gHikidashiSpringAccel = -tmp;
        }
        break;

    case 2:
        __repair_phase_ptr = (Unk80051C64 *)gHikidashiModel;
        oldVel = gHikidashiSpringVel;
        newVel = oldVel + *(u16 *)&gHikidashiSpringAccel;
        gHikidashiSpringVel = newVel;
        __repair_phase_ptr->m78 = __repair_phase_ptr->m78 - oldVel;
        if ((newVel << 16) <= 0) {
            St_type = 1;
            gDoorDemoFlg = 1;
            gHikidashiSpringVel = 0;
            gBackFuncRtn = 3;
            gGameStatusFlags |= 0x8000;
            /* fallthrough */
        } else {
            break;
        }
    case 3:
        holdCount = gHikidashiSpringVel + 1;
        gHikidashiSpringVel = holdCount;
        if ((s16)holdCount >= 5) {
            ((Unk80051C64 *)gHikidashiModel)->m78 = 0;
            pGame[0x8062] = 0;
            *(s32 *)(pGame + 0x82B4) = 0;
        }
        break;
    }
}
