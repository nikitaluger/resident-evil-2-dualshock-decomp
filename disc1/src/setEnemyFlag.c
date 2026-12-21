void setFlagBit(s32 arg0, u32 arg1);
extern s32 gGameStatusFlags;
extern s16 Save_stage_no[];

/**
 * Sets one bit in the per-enemy flag table for an ENEMY_WORK. The bit index is
 * Em_set_flg (0x1CE). The base word array is Enemy_flg (Save_stage_no + 0x30 s16
 * units) normally, or Enemy_flg2 (+0x40) once the save stage is 3 or later, or
 * when status flag 0x02000000 is set. setFlagBit selects the word and bit.
 */
void setEnemyFlag(void *pEnemyWork) {
    s16 *pFlagBits;

    if (Save_stage_no[0] >= 3) {
        pFlagBits = &Save_stage_no[0] + 0x40;
        setFlagBit((s32) pFlagBits, *(u8 *) ((u8 *) pEnemyWork + 0x1CE));
    } else if (gGameStatusFlags & 0x02000000) {
        pFlagBits = &Save_stage_no[0] + 0x40;
        setFlagBit((s32) pFlagBits, *(u8 *) ((u8 *) pEnemyWork + 0x1CE));
    } else {
        pFlagBits = &Save_stage_no[0] + 0x30;
        setFlagBit((s32) pFlagBits, *(u8 *) ((u8 *) pEnemyWork + 0x1CE));
    }
}
