extern s32 (*D_800C39B4)();
extern s32 D_800C3A1C;
s32 sioTransferByte(s32 arg0, s32 arg1);

void func_80097694(s32 arg0) {
    D_800C3A1C = D_800C39B4(arg0);
    sioTransferByte(arg0, -2);
}
