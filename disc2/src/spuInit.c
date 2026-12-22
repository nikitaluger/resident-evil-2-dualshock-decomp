/* identical to func_80078660 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 spuDelay(void);
void spuWriteDma(void *arg0, s32 arg1);
void biosPrintf(void *arg0, void *arg1);
extern s32 *gSpuRegisterBase;
extern s32 *g_pSpuDmaControl;
extern u16 g_spuMemAddr;
extern s32 g_spuDmaDirect;
extern s32 g_spuTransferState;
extern s32 gSpuAddrAlignEnabled;
extern s32 gSpuAddrShift;
extern s32 gSpuMemModeUnit;
extern s32 gSpuMemModeUnitMask;
extern s32 gSpuTransferBusy;
extern volatile s32 gSpuDmaCallbackAddr;
extern volatile s32 gSpuDmaPending;
extern s32 g_spuTimeoutFormat;
extern s32 D_80011DE8;
extern u8 g_spuZeroBuf[16];
extern s16 g_spuKonQueue[];
typedef struct { u8 pad00[0x180]; volatile u16 f180; volatile u16 f182; volatile u16 f184; volatile u16 f186; volatile u16 f188; volatile u16 f18A; volatile u16 f18C; volatile u16 f18E; volatile u16 f190; volatile u16 f192; volatile u16 f194; volatile u16 f196; volatile u16 f198; volatile u16 f19A; u8 pad19C[0x1AA - 0x19C]; volatile u16 f1AA; volatile u16 f1AC; volatile u16 f1AE; volatile u16 f1B0; volatile u16 f1B2; volatile u16 f1B4; volatile u16 f1B6; } SBase;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; u8 padC[4]; } SRow;
/**
 * Initialises the SPU: resets its control registers and waits for the reset transfer to complete, then
 * programs the mixer registers and clears the voice volume table. When arg0 is 0 it also resets every
 * voice to full volume and runs the key-on/key-off register delays before enabling the SPU.
 */
s32 spuInit(s32 arg0) {
    s32 n; u32 waitCount; s16 *volTable; SRow *voiceReg; s32 result;
    *g_pSpuDmaControl |= 0xB0000;
    g_spuDmaDirect = 0; g_spuTransferState = 0; g_spuMemAddr = 0;
    ((SBase *)gSpuRegisterBase)->f180 = 0;
    ((SBase *)gSpuRegisterBase)->f182 = 0;
    ((SBase *)gSpuRegisterBase)->f1AA = 0;
    spuDelay();
    ((SBase *)gSpuRegisterBase)->f180 = 0;
    ((SBase *)gSpuRegisterBase)->f182 = 0;
    waitCount = 0;
    while (((SBase *)gSpuRegisterBase)->f1AE & 0x7FF) {
        waitCount++;
        if (waitCount >= 0xF01) { biosPrintf(&g_spuTimeoutFormat, &D_80011DE8); break; }
    }
    n = 0; volTable = g_spuKonQueue;
    gSpuAddrAlignEnabled = 2; gSpuAddrShift = 3; gSpuMemModeUnit = 8; gSpuMemModeUnitMask = 7;
    ((SBase *)gSpuRegisterBase)->f1AC = 4;
    ((SBase *)gSpuRegisterBase)->f184 = 0;
    ((SBase *)gSpuRegisterBase)->f186 = 0;
    ((SBase *)gSpuRegisterBase)->f18C = 0xFFFF;
    ((SBase *)gSpuRegisterBase)->f18E = 0xFFFF;
    ((SBase *)gSpuRegisterBase)->f198 = 0;
    ((SBase *)gSpuRegisterBase)->f19A = 0;
    do { *volTable = 0; n++; volTable++; } while (n < 0xA);
    result = 0;
    if (arg0 == 0) {
        ((SBase *)gSpuRegisterBase)->f190 = 0;
        ((SBase *)gSpuRegisterBase)->f192 = 0;
        ((SBase *)gSpuRegisterBase)->f194 = 0;
        ((SBase *)gSpuRegisterBase)->f196 = 0;
        ((SBase *)gSpuRegisterBase)->f1B0 = 0;
        ((SBase *)gSpuRegisterBase)->f1B2 = 0;
        ((SBase *)gSpuRegisterBase)->f1B4 = 0;
        ((SBase *)gSpuRegisterBase)->f1B6 = 0;
        g_spuMemAddr = 0x200;
        spuWriteDma(g_spuZeroBuf, 0x10);
        n = 0; voiceReg = (SRow *)gSpuRegisterBase;
        do { voiceReg->f0 = 0; voiceReg->f2 = 0; voiceReg->f4 = 0x3FFF; voiceReg->f6 = 0x200; voiceReg->f8 = 0; voiceReg->fA = 0; voiceReg++; n++; } while (n < 0x18);
        ((SBase *)gSpuRegisterBase)->f188 = 0xFFFF;
        ((SBase *)gSpuRegisterBase)->f18A = 0xFF;
        spuDelay(); spuDelay(); spuDelay(); spuDelay();
        ((SBase *)gSpuRegisterBase)->f18C = 0xFFFF;
        ((SBase *)gSpuRegisterBase)->f18E = 0xFF;
        spuDelay(); spuDelay(); spuDelay();
        result = spuDelay();
        result = 0;
    }
    gSpuTransferBusy = 1;
    ((SBase *)gSpuRegisterBase)->f1AA = 0xC000;
    gSpuDmaCallbackAddr = 0;
    gSpuDmaPending = 0;
    return result;
}
