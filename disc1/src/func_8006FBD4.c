extern u16 gPadHeld;
extern s32 gKeyTrigger;
extern u8 gStatus_Sub_rtn0[];
extern s8 D_800D5BFC;
void stageSoundEffect();

void func_8006FBD4(void) {
    if ((gPadHeld & 0x4000) != 0) {
        u8 *pRtn;

        pRtn = &gStatus_Sub_rtn0[0];
        D_800D5BFC = 1;
        (*pRtn)++;
        stageSoundEffect(0x04040000, 0);
    } else {
        if ((gKeyTrigger & 0x3000) != 0) {
            stageSoundEffect(0x04060000, 0);
            gStatus_Sub_rtn0[0] = 0;
        }
    }
}
