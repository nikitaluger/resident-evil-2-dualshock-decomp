/* identical to func_80052CA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSysFlag;
extern s32 D_800D8C70[];
extern s16 D_800D47DE;
s32 randByte(void);

void func_80052C78(void) {
    u32 D0;
    u32 D1;

    if (gSysFlag & 0x01000000) {
        D0 = randByte();
    } else {
        D1 = D_800D8C70[0] << 1;
        D0 = ((D_800D8C70[0] + (D1 >> 16)) & 0xFFFF) + (D1 & 0xFFFF0000);
        D_800D8C70[0] = D0;
    }
    D_800D47DE = D0;
}
