/* ESP animation step: sprite group, frame time and hotspot. */
typedef struct SSEQUENCE {
    u8 pGp;      /* 0x00: sprite group */
    u8 nSpr;     /* 0x01: sprite count */
    u8 Time;     /* 0x02: frames this step lasts */
    u8 Twh;      /* 0x03 */
    s16 Hotx;    /* 0x04 */
    s16 Hoty;    /* 0x06 */
} SSEQUENCE;

/* ESP (effect sprite) work.  Fields this routine touches are named; the pads
 * keep the layout of the full record shared with the other ESP routines. */
typedef struct ESP_WORK {
    u8 Routine0;        /* 0x00 */
    u8 Routine1;        /* 0x01 */
    u8 Free0;           /* 0x02 */
    u8 Free1;           /* 0x03 */
    u16 Transx;         /* 0x04: transition scale X */
    u16 Transy;         /* 0x06: transition scale Y */
    u8 Add_x;           /* 0x08: horizontal acceleration */
    u8 Add_y;           /* 0x09: vertical acceleration */
    u8 pad0A[2];        /* 0x0A */
    s16 Speed_x;        /* 0x0C: horizontal speed */
    s16 Speed_y;        /* 0x0E: vertical speed */
    u8 pad10[8];        /* 0x10 */
    u16 Be_flg;         /* 0x18: active/pending flags */
    u8 Wk_no;           /* 0x1A: parent slot */
    u8 Padd0;           /* 0x1B: action selector (low 7 bits), 0x80 = hit */
    u8 Id;              /* 0x1C: effect id */
    u8 Id2;             /* 0x1D */
    u8 Type;            /* 0x1E */
    u8 Mov_cnt;         /* 0x1F */
    u8 Anm_time;        /* 0x20: frames left of the current animation step */
    u8 Anm_cnt;         /* 0x21: current animation step */
    s16 DirY;           /* 0x22: facing angle */
    s16 Mov_x;          /* 0x24: movement vector */
    s16 Mov_y;          /* 0x26 */
    s16 Mov_z;          /* 0x28 */
    u8 pad2A[0xA];      /* 0x2A */
    s16 Pos_x;          /* 0x34: world position */
    s16 Pos_y;          /* 0x36 */
    s16 Pos_z;          /* 0x38 */
    u8 pad3A[0xA];      /* 0x3A */
    s16 Cdir_x;         /* 0x44: direction angle X */
    s16 Cdir_y;         /* 0x46: direction angle Y */
    s16 Cdir_z;         /* 0x48: direction angle Z */
    u8 pad4A[0x26];     /* 0x4A */
    SSEQUENCE *pAnmseq; /* 0x70: animation sequence */
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern u8 gIdentityMatrix[];
s32 spawnEsp(s32, s16, u8 *, void *);
void soundEffect(s32, s32 *);

/**
 * Runs the pending ESP action selected by the mode byte: it restores full
 * scale, jumps the animation to step 10 and clears the motion state.  Mode 0
 * then spawns an impact burst with its sound; modes 1 and 2 set the effect's
 * direction; the mode is marked done so the action runs once.
 */
void execEspAction(void) {
    s32 pos[3];
    s32 moveVec[3];
    SSEQUENCE *pSeq;

    gEspWork->Transx = 0x1000;
    gEspWork->Transy = 0x1000;
    gEspWork->Anm_cnt = 10;
    pSeq = gEspWork->pAnmseq + gEspWork->Anm_cnt;
    gEspWork->Anm_time = pSeq->Time;
    gEspWork->Speed_x = 0;
    gEspWork->Add_x = 0;
    gEspWork->Speed_y = 0;
    gEspWork->Add_y = 0;
    gEspWork->Routine1 = 0;
    switch (gEspWork->Padd0 & 0x7F) {
    case 0:
        gEspWork->Padd0 = 3;
        gEspWork->Cdir_z = 0;
        if ((s8) gEspWork->Padd0 & 0x80) {
            return;
        }
        pos[0] = gEspWork->Pos_x;
        pos[1] = gEspWork->Pos_y;
        pos[2] = gEspWork->Pos_z;
        moveVec[0] = gEspWork->Mov_x;
        moveVec[1] = gEspWork->Mov_y;
        moveVec[2] = gEspWork->Mov_z;
        soundEffect(0x031D0001, pos);
        spawnEsp(0x04091800, gEspWork->DirY, gIdentityMatrix, &gEspWork->Pos_x);
        return;
    case 1:
        gEspWork->Padd0 = 3;
        gEspWork->Cdir_x = 0x400;
        gEspWork->Cdir_y = 0x800;
        gEspWork->Cdir_z = 0;
        break;
    case 2:
        gEspWork->Padd0 = 3;
        gEspWork->Cdir_x = 0xC00;
        gEspWork->Cdir_y = 0x800;
        gEspWork->Cdir_z = 0;
        break;
    default:
        return;
    }
}
