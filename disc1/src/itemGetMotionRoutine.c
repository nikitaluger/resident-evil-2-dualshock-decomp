extern s32 D_80010EF8[]; /* jump table */
extern s32 gGameStatusFlags[];
extern s32 gStopFlags;
extern s8 St_type;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;

s32 updateMotionSequence(u8 *, s32, s32, s32);

/**
 * Per-frame state machine for a work object's motion sequence, reached through a routine table. States
 * 0 and 4 start motion 6 (0x70006) and advance it with updateMotionSequence using the normal (0x200)
 * or late-frame (0x10200) flag word; state 2 raises the item-get status screen (St_type 2, status flag
 * 0x8000) and backs up the stop flags; state 6 clears the busy/lock status bits once it is over.
 */
void itemGetMotionRoutine(u8 *pWork, s32 pKan, s32 pSeq) {
    switch (pWork[6]) {
    case 0:
        *(s32 *)(pWork + 0x14C) = 0x70006;
        pWork[6] = 1;
        *(s32 *)(pWork + 0x144) = 0;
        gGameStatusFlags[0] |= 0xC0;
        /* fallthrough */
    case 1:
        pWork[6] += updateMotionSequence(pWork, pKan, pSeq, 0x200);
        break;
    case 2:
        St_type = 2;
        gDoorDemoFlg = 1;
        gGameStatusFlags[0] |= 0x8000;
        gStopFlagsBak = gStopFlags;
        pWork[6] = 3;
        break;
    case 3:
        break;
    case 4:
        *(s32 *)(pWork + 0x14C) = 0x70006;
        pWork[6] = 5;
        /* fallthrough */
    case 5:
        pWork[6] += updateMotionSequence(pWork, pKan, pSeq, 0x10200);
        break;
    case 6:
        *(s32 *)(pWork + 4) = 1;
        gGameStatusFlags[0] &= ~0x80;
        gGameStatusFlags[0] &= ~0x40;
        break;
    }
}
