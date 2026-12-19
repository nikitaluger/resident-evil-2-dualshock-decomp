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

extern ESP_WORK *gEspCurrent;
extern void (*gEspRoutines[])();
void espUpdatePosition(void);

/**
 * Per-slot ESP (effect) update: dispatches the slot's two behavior routines, integrates its position
 * from speed and acceleration when motion is enabled, and steps through its animation sequence when
 * animation is enabled. Ends the effect when the sequence reaches a terminator.
 */
void espUpdateSlot(s32 arg0) {
    SSEQUENCE *pSeq;

    if (arg0 != 0) {
        gEspRoutines[gEspCurrent->Routine0]();
    }
    espUpdatePosition();
    gEspRoutines[gEspCurrent->Routine1]();
    if ((gEspCurrent->Be_flg & 2) != 0) {
        gEspCurrent->Mov_x = (s16) (gEspCurrent->Mov_x + gEspCurrent->Speed_x);
        gEspCurrent->Mov_y = (s16) (gEspCurrent->Mov_y + gEspCurrent->Speed_y);
        gEspCurrent->Mov_z = (s16) (gEspCurrent->Mov_z + gEspCurrent->Speed_z);
        gEspCurrent->Speed_x = (s16) (gEspCurrent->Speed_x + (s8) gEspCurrent->Add_x);
        gEspCurrent->Speed_y = (s16) (gEspCurrent->Speed_y + (s8) gEspCurrent->Add_y);
        gEspCurrent->Speed_z = (s16) (gEspCurrent->Speed_z + (s8) gEspCurrent->Add_z);
    }
    if ((gEspCurrent->Be_flg & 1) != 0) {
        if (gEspCurrent->Anm_time == 0) {
            gEspCurrent->Anm_cnt = (u8) (gEspCurrent->Anm_cnt + (gEspCurrent->Be_flg & 1));
            pSeq = &gEspCurrent->pAnmseq[gEspCurrent->Anm_cnt];
            if (pSeq->Time == 0) {
                if (pSeq->pGp == 0) {
                    gEspCurrent->Be_flg = gEspCurrent->Routine0 = gEspCurrent->Routine1 = 0;
                }
            } else if (pSeq->Time == 0xFF) {
                gEspCurrent->Anm_cnt = pSeq->pGp;
                pSeq = gEspCurrent->pAnmseq;
                pSeq += gEspCurrent->Anm_cnt;
            }
            gEspCurrent->Anm_time = pSeq->Time;
        }
        gEspCurrent->Anm_time = (u8) (gEspCurrent->Anm_time - 1);
    }
}
