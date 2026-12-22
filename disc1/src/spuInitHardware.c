s32 spuDelay(void);
void spuDmaWrite(void *data, s32 size);
void biosA0Printf(void *fmt, void *arg);
extern s32 *spuRegs;
extern s32 *gSpuDmaCtrl;
extern u16 spuTransferAddr;
extern s32 spuTransferLock;
extern s32 D_800AB23C;
extern s32 gSpuAddrAlignEnable;
extern s32 gSpuAddrShift;
extern s32 gSpuAddrAlignBoundary;
extern s32 gSpuMemAlignMask;
extern s32 _spu_inTransfer;
extern volatile s32 gSpuTransferCallback;
extern volatile s32 gSpuTransferStatus;
extern s32 spuTimeoutFmt;
extern s32 spuWaitResetStr;
extern u8 gSpuInitTransferData[16];
extern s16 gSpuKeyOnShadowLo[];

typedef struct {
    u8 pad00[0x180];
    volatile u16 f180;
    volatile u16 f182;
    volatile u16 f184;
    volatile u16 f186;
    volatile u16 f188;
    volatile u16 f18A;
    volatile u16 f18C;
    volatile u16 f18E;
    volatile u16 f190;
    volatile u16 f192;
    volatile u16 f194;
    volatile u16 f196;
    volatile u16 f198;
    volatile u16 f19A;
    u8 pad19C[0x1AA - 0x19C];
    volatile u16 f1AA;
    volatile u16 f1AC;
    volatile u16 f1AE;
    volatile u16 f1B0;
    volatile u16 f1B2;
    volatile u16 f1B4;
    volatile u16 f1B6;
} SBase;

typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; u8 padC[4]; } SRow;

/**
 * Initializes SPU hardware registers and voice state; when mode is zero it
 * also clears all voice registers and uploads the default SPU table.
 */
s32 spuInitHardware(s32 mode) {
    s32 i;
    u32 timeout;
    s16 *voicePtr;
    SRow *voice;
    s32 result;

    *gSpuDmaCtrl |= 0xB0000;
    spuTransferLock = 0;
    D_800AB23C = 0;
    spuTransferAddr = 0;
    ((SBase *)spuRegs)->f180 = 0;
    ((SBase *)spuRegs)->f182 = 0;
    ((SBase *)spuRegs)->f1AA = 0;
    spuDelay();
    ((SBase *)spuRegs)->f180 = 0;
    ((SBase *)spuRegs)->f182 = 0;
    timeout = 0;
    while (((SBase *)spuRegs)->f1AE & 0x7FF) {
        timeout++;
        if (timeout >= 0xF01) {
            biosA0Printf(&spuTimeoutFmt, &spuWaitResetStr);
            break;
        }
    }
    i = 0;
    voicePtr = gSpuKeyOnShadowLo;
    gSpuAddrAlignEnable = 2;
    gSpuAddrShift = 3;
    gSpuAddrAlignBoundary = 8;
    gSpuMemAlignMask = 7;
    ((SBase *)spuRegs)->f1AC = 4;
    ((SBase *)spuRegs)->f184 = 0;
    ((SBase *)spuRegs)->f186 = 0;
    ((SBase *)spuRegs)->f18C = 0xFFFF;
    ((SBase *)spuRegs)->f18E = 0xFFFF;
    ((SBase *)spuRegs)->f198 = 0;
    ((SBase *)spuRegs)->f19A = 0;
    do {
        *voicePtr = 0;
        i++;
        voicePtr++;
    } while (i < 0xA);
    result = 0;
    if (mode == 0) {
        ((SBase *)spuRegs)->f190 = 0;
        ((SBase *)spuRegs)->f192 = 0;
        ((SBase *)spuRegs)->f194 = 0;
        ((SBase *)spuRegs)->f196 = 0;
        ((SBase *)spuRegs)->f1B0 = 0;
        ((SBase *)spuRegs)->f1B2 = 0;
        ((SBase *)spuRegs)->f1B4 = 0;
        ((SBase *)spuRegs)->f1B6 = 0;
        spuTransferAddr = 0x200;
        spuDmaWrite(gSpuInitTransferData, 0x10);
        i = 0;
        voice = (SRow *)spuRegs;
        do {
            voice->f0 = 0;
            voice->f2 = 0;
            voice->f4 = 0x3FFF;
            voice->f6 = 0x200;
            voice->f8 = 0;
            voice->fA = 0;
            voice++;
            i++;
        } while (i < 0x18);
        ((SBase *)spuRegs)->f188 = 0xFFFF;
        ((SBase *)spuRegs)->f18A = 0xFF;
        spuDelay();
        spuDelay();
        spuDelay();
        spuDelay();
        ((SBase *)spuRegs)->f18C = 0xFFFF;
        ((SBase *)spuRegs)->f18E = 0xFF;
        spuDelay();
        spuDelay();
        spuDelay();
        result = spuDelay();
        result = 0;
    }
    _spu_inTransfer = 1;
    ((SBase *)spuRegs)->f1AA = 0xC000;
    gSpuTransferCallback = 0;
    gSpuTransferStatus = 0;
    return result;
}
