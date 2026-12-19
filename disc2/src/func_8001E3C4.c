/* identical to func_8001E3C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;
s32 func_80015FE8(void);

void func_8001E3C4(void) {
    s32 temp_anm;

    {
        ESP_WORK *p = D_800DCB88;
        p->f21 = (u8) p->f12;
        p->f18 = 0x8003;
    }
    temp_anm = D_800DCB88->f70 + D_800DCB88->f21 * 8;
    D_800DCB88->f20 = *(u8 *)(temp_anm + 2);
    if (D_800DCB88->Type != 6) {
        D_800DCB88->f10 = (s16) ((func_80015FE8() % 4) * 5);
        D_800DCB88->f0E = (u16) (D_800DCB88->f0E + (func_80015FE8() % 3) * -10);
    }
}
