typedef struct {
    u8 pGp;
    u8 nSpr;
    u8 Time;
    u8 Twh;
    s16 Hotx;
    s16 Hoty;
} SSEQUENCE;

typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Free0;
    u8 Free1;
    s16 Transx;
    s16 Transy;
    u8 Add_x;
    u8 Add_y;
    u8 pad0A[2];
    s16 Speed_x;
    s16 Speed_y;
    u8 pad10[8];
    s16 Be_flg;
    u8 Wk_no;
    u8 Padd0;
    u8 Id;
    u8 pad1D[3];
    u8 Anm_time;
    u8 Anm_cnt;
    s16 DirY;
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u8 pad2A[0xA];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 pad3A[0xA];
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u8 pad4A[0x26];
    SSEQUENCE *pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern u8 gIdentityMatrix[];
s32 spawnEspEffect(s32, s16, u8 *, void *);
void stageSoundEffect(s32, s32 *);

#define ANGLE_90  0x400
#define ANGLE_180 0x800
#define ANGLE_270 0xC00

/**
 * Initializes the current ESP effect slot: unit transform, cleared speeds and
 * adders, and the animation time taken from sequence entry 10. The low 7 bits
 * of Padd0 pick the variant: 0 spawns a burst child effect at the slot's
 * position (with its sound), 1/2 face the effect in a fixed direction.
 * The variant is marked handled by setting Padd0 to 3.
 */
void espInitEffect(void) {
    s32 pos[3];
    s32 mov[3];
    SSEQUENCE *pAnm;

    gEspCurrent->Transx = 0x1000;
    gEspCurrent->Transy = 0x1000;
    gEspCurrent->Anm_cnt = 10;
    pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt;
    gEspCurrent->Anm_time = pAnm->Time;
    gEspCurrent->Speed_x = 0;
    gEspCurrent->Add_x = 0;
    gEspCurrent->Speed_y = 0;
    gEspCurrent->Add_y = 0;
    gEspCurrent->Routine1 = 0;
    switch (gEspCurrent->Padd0 & 0x7F) {
    case 0:
        gEspCurrent->Padd0 = 3;
        gEspCurrent->Cdir_z = 0;
        if ((s8) gEspCurrent->Padd0 & 0x80) {
            return;
        }
        pos[0] = gEspCurrent->Pos_x;
        pos[1] = gEspCurrent->Pos_y;
        pos[2] = gEspCurrent->Pos_z;
        mov[0] = gEspCurrent->Mov_x;
        mov[1] = gEspCurrent->Mov_y;
        mov[2] = gEspCurrent->Mov_z;
        /* sound: bank 3, cue 0x1D, 3D mode */
        stageSoundEffect(0x031D0001, pos);
        /* spawn effect id 4, type 9, magnitude 0x1800 at the slot position */
        spawnEspEffect(0x04091800, gEspCurrent->DirY, gIdentityMatrix, &gEspCurrent->Pos_x);
        return;
    case 1:
        gEspCurrent->Padd0 = 3;
        gEspCurrent->Cdir_x = ANGLE_90;
        gEspCurrent->Cdir_y = ANGLE_180;
        gEspCurrent->Cdir_z = 0;
        break;
    case 2:
        gEspCurrent->Padd0 = 3;
        gEspCurrent->Cdir_x = ANGLE_270;
        gEspCurrent->Cdir_y = ANGLE_180;
        gEspCurrent->Cdir_z = 0;
        break;
    default:
        return;
    }
}
