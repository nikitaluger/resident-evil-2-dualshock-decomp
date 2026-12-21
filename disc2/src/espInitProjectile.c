typedef struct {
    u8 pad[2];
    u8 Time;      /* 0x02: frame time */
    u8 pad2[5];
} SSEQUENCE;

typedef struct {
    u8 Routine0;        /* 0x00 */
    u8 Routine1;        /* 0x01 */
    u8 pad02[9];        /* 0x02 */
    u8 unk0B;           /* 0x0B: spawn variant byte */
    u8 pad0C[0xC];      /* 0x0C */
    u16 Be_flg;         /* 0x18: effect state bits */
    u8 pad1A;           /* 0x1A */
    u8 State;           /* 0x1B: effect state */
    u8 pad1C[4];        /* 0x1C */
    u8 Anm_time;        /* 0x20: current sequence frame time */
    u8 Anm_cnt;         /* 0x21: current sequence index */
    u8 pad22[8];        /* 0x22 */
    u16 Ef_flg;         /* 0x2A: effect flags */
    u8 pad2C[0x44];     /* 0x2C */
    SSEQUENCE *pAnmseq; /* 0x70: animation sequence table */
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern u16 gGameFlagMask[];

s32 randByte(void);
void updateEspMotion(void);

/**
 * Initialises an ESP projectile effect: sets its update routines and state bits,
 * moves the animation cursor to sequence 0x12 and copies that sequence's frame
 * time, randomises a spawn variant byte when the game flag is in mode 9, and then
 * advances the effect one step.
 */
void espInitProjectile(void) {
    ESP_WORK *esp;
    /* Unused, but they keep the original 0x30-byte stack frame. */
    s32 sp10[3];
    s8 sp20[3];

    gEspWork->State = gGameFlagMask[0] - 9;
    gEspWork->Routine0 = 0x16;
    gEspWork->Routine1 = 0xF;
    esp = gEspWork;
    esp->Be_flg = 0xB403;
    esp->Anm_cnt = 0x12;
    esp->Ef_flg |= 0x20;
    {
        SSEQUENCE *pAnm = gEspWork->pAnmseq + gEspWork->Anm_cnt;
        gEspWork->Anm_time = pAnm->Time;
    }
    if ((gGameFlagMask[0] & 0x1F) == 9) {
        gEspWork->unk0B = randByte() % 3 + 0xA;
    } else {
        gEspWork->unk0B = 0xF;
    }
    updateEspMotion();
}
