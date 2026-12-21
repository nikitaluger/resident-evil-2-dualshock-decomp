/* Partial candidate from function #17179869603 in project #4; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *D_800A2648;
extern s32 *gPadVibSlot;
extern s8 D_800CBBD8;
extern s8 D_800CBBD9;
extern char D_800EAA90[];
extern char gPadVibSlots[];

void func_800396B0(void) {
    s32 var_v1;
    u32 var_a0;

    var_a0 = 0;
    var_v1 = 0;
    do {
        *(D_800EAA90 + var_v1) = 0;
        *(gPadVibSlots + var_v1) = 0;
        var_a0 += 1;
        var_v1 += 0xA;
    } while (var_a0 < 0x21U);
    D_800A2648 = D_800EAA90;
    gPadVibSlot = gPadVibSlots;
    D_800CBBD9 = 0;
    D_800CBBD8 = 0;
}
