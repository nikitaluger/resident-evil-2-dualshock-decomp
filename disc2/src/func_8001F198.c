/* identical to func_8001F198 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;
extern u16 D_800CFCBE[];

s32 func_80015FE8(void);
void func_8001ED9C(void);

void func_8001F198(void) {
    ESP_WORK *esp;
    s32 sp10[3];
    s8 sp20[3];

    D_800DCB88->f1B = D_800CFCBE[0] - 9;
    D_800DCB88->f0 = 0x16;
    D_800DCB88->f1 = 0xF;
    esp = D_800DCB88;
    esp->f18 = 0xB403;
    esp->f21 = 0x12;
    esp->f2A |= 0x20;
    {
        u8 *p = (u8 *)D_800DCB88->f70;
        p += D_800DCB88->f21 * 8;
        D_800DCB88->f20 = p[2];
    }
    if ((D_800CFCBE[0] & 0x1F) == 9) {
        D_800DCB88->fB = func_80015FE8() % 3 + 0xA;
    } else {
        D_800DCB88->fB = 0xF;
    }
    func_8001ED9C();
}
