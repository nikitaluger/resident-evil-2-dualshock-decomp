extern u8 *gCdReg0;
extern u8 *gCdReg1;
extern u8 *gCdReg2;
extern u8 *gCdReg3;
extern s16 *gSpuRegBase;

/**
 * Initializes CD audio mixing: restores SPU main volume if muted, sets CD and master volumes,
 * enables SPU CD audio, then programs the CD audio mode via CD registers.
 */
s32 initCdAudio(void) {
    u8 param[4];

    if (*(u16 *)((u8 *)gSpuRegBase + 0x1B8) == 0) {
        if (*(u16 *)((u8 *)gSpuRegBase + 0x1BA) == 0) {
            *(u16 *)((u8 *)gSpuRegBase + 0x180) = 0x3FFF;
            *(u16 *)((u8 *)gSpuRegBase + 0x182) = 0x3FFF;
        }
    }
    *(u16 *)((u8 *)gSpuRegBase + 0x1B0) = 0x3FFF;
    *(u16 *)((u8 *)gSpuRegBase + 0x1B2) = 0x3FFF;
    *(u16 *)((u8 *)gSpuRegBase + 0x1AA) = 0xC001;
    param[2] = 0x80;
    param[0] = 0x80;
    param[3] = 0;
    param[1] = 0;
    *gCdReg0 = 2;
    *gCdReg2 = param[0];
    *gCdReg3 = param[1];
    *gCdReg0 = 3;
    *gCdReg1 = param[2];
    *gCdReg2 = param[3];
    *gCdReg3 = 0x20;
    return 0;
}
