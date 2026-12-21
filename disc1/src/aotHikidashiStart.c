extern SceAotEntry *pCAot;
extern void *gBackFunc;
extern s8 gBackFuncRtn;
extern s8 gHikidashiObjNo;
extern s8 gHikidashiItemObjNo;
extern void aotHikidashiMotion(void);

/**
 * Starts the drawer ("hikidashi") front function: latches the two room-object numbers from the
 * current AOT entry's payload (the drawer model that aotHikidashiMotion animates, and the item
 * object whose TMD mapping id the status screen reads for a texture page), then installs
 * aotHikidashiMotion as the per-frame back function.
 */
s32 aotHikidashiStart(void) {
    SceAotEntry *pAot;
    u16 *pData;
    u16 itemObjNo;

    pAot = pCAot;
    gHikidashiObjNo = (s8) pAot->Data[0];
    pData = (u16 *) ((s8 *) pAot + 0xE);
    itemObjNo = *pData;
    gBackFunc = (void *) aotHikidashiMotion;
    gBackFuncRtn = 0;
    gHikidashiItemObjNo = (s8) itemObjNo;
    return 0;
}
