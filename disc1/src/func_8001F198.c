typedef struct {
    /* 0x00 */ u8 f0;
    /* 0x01 */ u8 f1;
    /* 0x02 */ u8 pad02[9];
    /* 0x0B */ u8 fB;
    /* 0x0C */ u8 pad0C[0xC];
    /* 0x18 */ u16 f18;
    /* 0x1A */ u8 f1A;
    /* 0x1B */ u8 f1B;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ u8 f20;
    /* 0x21 */ u8 f21;
    /* 0x22 */ u8 pad22[8];
    /* 0x2A */ u16 f2A;
    /* 0x2C */ u8 pad2C[0x44];
    /* 0x70 */ s32 f70;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern u16 D_800CFD06[];

s32 Rnd(void);
void espProjectileUpdate(void);

void func_8001F198(void) {
    ESP_WORK *esp;
    s32 sp10[3];
    s8 sp20[3];

    gEspCurrent->f1B = D_800CFD06[0] - 9;
    gEspCurrent->f0 = 0x16;
    gEspCurrent->f1 = 0xF;
    esp = gEspCurrent;
    esp->f18 = 0xB403;
    esp->f21 = 0x12;
    esp->f2A |= 0x20;
    {
        u8 *p = (u8 *)gEspCurrent->f70;
        p += gEspCurrent->f21 * 8;
        gEspCurrent->f20 = p[2];
    }
    if ((D_800CFD06[0] & 0x1F) == 9) {
        gEspCurrent->fB = Rnd() % 3 + 0xA;
    } else {
        gEspCurrent->fB = 0xF;
    }
    espProjectileUpdate();
}
