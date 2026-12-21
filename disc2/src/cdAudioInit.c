/* identical to func_80088484 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gCdStatusReg;
extern u8 *gCdCommandReg;
extern u8 *gCdParamReg;
extern u8 *gCdReg3;
extern s16 *gSpuRegBase;

/**
 * Initialises the CD-DA audio path: unmutes the SPU main volume when it is zero, raises the CD input
 * volume, enables the SPU with CD audio, and programs the CD mixer gains through the CD-ROM register
 * interface.
 */
s32 cdAudioInit(void) {
    u8 mixGain[4];

    if (*(u16 *)((u8 *)gSpuRegBase + 0x1B8) == 0) {
        if (*(u16 *)((u8 *)gSpuRegBase + 0x1BA) == 0) {
            *(u16 *)((u8 *)gSpuRegBase + 0x180) = 0x3FFF;
            *(u16 *)((u8 *)gSpuRegBase + 0x182) = 0x3FFF;
        }
    }
    *(u16 *)((u8 *)gSpuRegBase + 0x1B0) = 0x3FFF;
    *(u16 *)((u8 *)gSpuRegBase + 0x1B2) = 0x3FFF;
    *(u16 *)((u8 *)gSpuRegBase + 0x1AA) = 0xC001;
    mixGain[2] = 0x80;
    mixGain[0] = 0x80;
    mixGain[3] = 0;
    mixGain[1] = 0;
    *gCdStatusReg = 2;
    *gCdParamReg = mixGain[0];
    *gCdReg3 = mixGain[1];
    *gCdStatusReg = 3;
    *gCdCommandReg = mixGain[2];
    *gCdParamReg = mixGain[3];
    *gCdReg3 = 0x20;
    return 0;
}
