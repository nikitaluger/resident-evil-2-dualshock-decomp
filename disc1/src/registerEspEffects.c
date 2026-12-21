extern u8 espEffectIds[];
extern s32 *pEspdt[];
extern s32 *pEspmv[];

/**
 * Registers up to eight ESP effects from a loaded effect core: records each effect id in espEffectIds,
 * then fills pEspdt with the effect's data address (offset table entry plus dataBase) and pEspmv with
 * the move table that follows the effect header. Returns how many effects were registered (stops early
 * at id 0xFF).
 */
u8 registerEspEffects(u8 *idList, s32 *pLastOffset, u32 dataBase, u32 idTableOfs) {
    u32 nDat;
    u32 unk02;
    u32 effectId;
    u32 i;
    u32 dataAddr;

    i = 0;
    while (i < 8) {
        effectId = espEffectIds[i + idTableOfs] = idList[i];

        if (effectId == 0xFF) {
            break;
        }

        dataAddr = *(pLastOffset - i);
        i++;

        dataAddr += dataBase;

        pEspdt[effectId] = (s32 *)dataAddr;
        nDat = *(u32 *)dataAddr;
        unk02 = nDat >> 16;
        nDat &= 0xFFFF;
        dataAddr += (nDat * 2 + unk02 + 2) * 4;
        pEspmv[effectId] = (s32 *)dataAddr;
    }

    return i;
}
