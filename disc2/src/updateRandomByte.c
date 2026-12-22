/* identical to func_80052CA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSysFlag;
extern s32 gRngSeed[];
extern s16 D_800D47DE;
s32 randByte(void);

/* Advances the shared PRNG and publishes a fresh random byte: uses the hardware generator when the 0x01000000 system flag is set, otherwise updates the 32-bit software state with a rotate-and-add step. */ void updateRandomByte(void) {
    u32 D0;
    u32 shifted;

    if (gSysFlag & 0x01000000) {
        D0 = randByte();
    } else {
        shifted = gRngSeed[0] << 1;
        D0 = ((gRngSeed[0] + (shifted >> 16)) & 0xFFFF) + (shifted & 0xFFFF0000);
        gRngSeed[0] = D0;
    }
    D_800D47DE = D0;
}
