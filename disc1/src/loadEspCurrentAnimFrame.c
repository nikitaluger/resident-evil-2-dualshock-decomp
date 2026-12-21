typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 pad02[0x0C];
    u16 Speed_y;
    s16 Speed_z;
    u16 Free3;
    u8 pad14[4];
    u16 Be_flg;
    u8 pad1A;
    s8 Padd0;
    u8 pad1C[2];
    u8 Type;
    u8 pad1F;
    u8 Anm_time;
    u8 Anm_cnt;
    u8 pad22[0x4E];
    s32 pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
s32 Rnd(void);

/**
 * Loads the current ESP animation frame from its sequence entry (indexed by
 * Free3), sets Be_flg to 0x8003, and for non-type-6 effects randomizes the
 * vertical and forward speed offsets.
 */
void loadEspCurrentAnimFrame(void) {
    s32 temp_anm;

    {
        ESP_WORK *p = gEspCurrent;
        p->Anm_cnt = (u8) p->Free3;
        p->Be_flg = 0x8003;
    }
    temp_anm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt * 8;
    gEspCurrent->Anm_time = *(u8 *)(temp_anm + 2);
    if (gEspCurrent->Type != 6) {
        gEspCurrent->Speed_z = (s16) ((Rnd() % 4) * 5);
        gEspCurrent->Speed_y = (u16) (gEspCurrent->Speed_y + (Rnd() % 3) * -10);
    }
}
