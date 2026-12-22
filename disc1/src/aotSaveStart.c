extern s32 gStopFlags;
extern s8 gBackFuncRtn[];
extern void *gBackFunc;
extern s8 gAotSaveParamAndSeVolume;
extern s32 gStopFlagsBak;
extern void *pCAot;
extern void saveEntrance(void);

/**
 * AOT handler for the save point (typewriter): installs saveEntrance as the per-frame back function,
 * backs up the stop flags, freezes gameplay by setting the stop flags to 0xFF000000, and latches the
 * first data word of the AOT entry.
 */
s32 aotSaveStart(void) {
    gte_decl_u16_a0(aotParam);
    {
        gte_decl_ptr_v1(SceAotEntry, pAot);
        pAot = (SceAotEntry *) pCAot;
        do { gBackFunc = &saveEntrance; } while (0);
        gStopFlagsBak = gStopFlags;
        gBackFuncRtn[0] = 0;
        aotParam = pAot->Data[0];
    }
    {
        gte_decl_oldv_v1(stopMask);
        stopMask = 0xFF000000;
        gStopFlags |= stopMask;
    }
    gAotSaveParamAndSeVolume = (s8) aotParam;
    return 0;
}
