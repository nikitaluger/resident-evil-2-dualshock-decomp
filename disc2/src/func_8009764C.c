/* identical to func_80097694 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 (*D_800C3970)();
extern s32 D_800C39D8;
s32 sioTransferByte(s32 arg0, s32 arg1);

void func_8009764C(s32 arg0) {
    D_800C39D8 = D_800C3970(arg0);
    sioTransferByte(arg0, -2);
}
