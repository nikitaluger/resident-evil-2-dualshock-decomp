/* identical to stepEspWorkMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pGp;
    u8 pad1;
    u8 Time;
    u8 pad3;
    s32 unk4;
} SSEQUENCE;

typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 pad2[6];
    s8 Add_x;
    s8 Add_y;
    s8 Add_z;
    u8 padB;
    s16 Speed_x;
    s16 Speed_y;
    s16 Speed_z;
    u8 pad12[6];
    u16 Be_flg;
    u8 pad1A[6];
    u8 Anm_time;
    u8 Anm_cnt;
    u8 pad22[2];
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u8 pad2A[0x46];
    SSEQUENCE *pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern void (*gEspRoutineTable[])();
void updateEspWorldPosition(void);

/**
 * Advances one ESP (effect sprite) work entry by a frame: optionally runs the entry's first motion
 * routine, updates its world position, runs the second routine, integrates movement from speed while
 * the move flag is set, and steps the animation sequence when the animate flag is set.
 */
void stepEspWorkMotion(s32 runRoutine0) {
    SSEQUENCE *pSeq;

    if (runRoutine0 != 0) {
        gEspRoutineTable[gEspWork->Routine0]();
    }
    updateEspWorldPosition();
    gEspRoutineTable[gEspWork->Routine1]();
    if ((gEspWork->Be_flg & 2) != 0) {
        gEspWork->Mov_x = (s16) (gEspWork->Mov_x + gEspWork->Speed_x);
        gEspWork->Mov_y = (s16) (gEspWork->Mov_y + gEspWork->Speed_y);
        gEspWork->Mov_z = (s16) (gEspWork->Mov_z + gEspWork->Speed_z);
        gEspWork->Speed_x = (s16) (gEspWork->Speed_x + (s8) gEspWork->Add_x);
        gEspWork->Speed_y = (s16) (gEspWork->Speed_y + (s8) gEspWork->Add_y);
        gEspWork->Speed_z = (s16) (gEspWork->Speed_z + (s8) gEspWork->Add_z);
    }
    if ((gEspWork->Be_flg & 1) != 0) {
        if (gEspWork->Anm_time == 0) {
            gEspWork->Anm_cnt = (u8) (gEspWork->Anm_cnt + (gEspWork->Be_flg & 1));
            pSeq = &gEspWork->pAnmseq[gEspWork->Anm_cnt];
            if (pSeq->Time == 0) {
                if (pSeq->pGp == 0) {
                    gEspWork->Be_flg = gEspWork->Routine0 = gEspWork->Routine1 = 0;
                }
            } else if (pSeq->Time == 0xFF) {
                gEspWork->Anm_cnt = pSeq->pGp;
                pSeq = gEspWork->pAnmseq;
                pSeq += gEspWork->Anm_cnt;
            }
            gEspWork->Anm_time = pSeq->Time;
        }
        gEspWork->Anm_time = (u8) (gEspWork->Anm_time - 1);
    }
}
