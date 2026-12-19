typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 pad2[0xC];
    u16 f0E;
    s16 f10;
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A;
    s8 Padd0;
    u8 pad1C[2];
    u8 Type;
    u8 pad1F;
    u8 f20;
    u8 f21;
    u8 pad22[0x4E];
    s32 f70;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
s32 Rnd(void);

void func_8001E3C4(void) {
    s32 temp_anm;

    {
        ESP_WORK *p = gEspCurrent;
        p->f21 = (u8) p->f12;
        p->f18 = 0x8003;
    }
    temp_anm = gEspCurrent->f70 + gEspCurrent->f21 * 8;
    gEspCurrent->f20 = *(u8 *)(temp_anm + 2);
    if (gEspCurrent->Type != 6) {
        gEspCurrent->f10 = (s16) ((Rnd() % 4) * 5);
        gEspCurrent->f0E = (u16) (gEspCurrent->f0E + (Rnd() % 3) * -10);
    }
}
