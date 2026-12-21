typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 pad2[0xC];
    u16 Speed_y;     /* 0x0E */
    s16 Speed_z;     /* 0x10 */
    u16 Free3;       /* 0x12: sequence counter + bevel bits */
    u8 pad14[4];
    u16 Be_flg;      /* 0x18: bevel/active flags */
    u8 pad1A;
    s8 Padd0;
    u8 pad1C[2];
    u8 Type;         /* 0x1E: effect type */
    u8 pad1F;
    u8 Anm_time;     /* 0x20: frame id of the current animation step */
    u8 Anm_cnt;      /* 0x21: index into the animation sequence */
    u8 pad22[0x4E];
    u8 *pAnmseq;     /* 0x70: animation sequence, 8-byte frame entries */
} ESP_WORK;

extern ESP_WORK *gEspWork;
s32 randByte(void);

/**
 * Loads the current animation frame of the active ESP effect: it copies the
 * sequence counter from Free3 into Anm_cnt, forces the bevel flags, reads the
 * frame id from the animation sequence table into Anm_time, and for every
 * effect type except 6 adds a small random spread to the effect's Y/Z speed.
 */
void loadEspCurrentAnimFrame(void) {
    u8 *anmEntry;

    {
        ESP_WORK *pEsp = gEspWork;
        pEsp->Anm_cnt = (u8) pEsp->Free3;
        pEsp->Be_flg = 0x8003;
    }
    anmEntry = gEspWork->pAnmseq + gEspWork->Anm_cnt * 8;
    gEspWork->Anm_time = *(u8 *)(anmEntry + 2);
    if (gEspWork->Type != 6) {
        gEspWork->Speed_z = (s16) ((randByte() % 4) * 5);
        gEspWork->Speed_y = (u16) (gEspWork->Speed_y + (randByte() % 3) * -10);
    }
}
