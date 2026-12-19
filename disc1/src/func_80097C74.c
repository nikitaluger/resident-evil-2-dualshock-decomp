typedef struct padPort {
    u8 pad00[0x0C];
    struct padPort *unk0C;
    struct padPort *unk10;
    void *unk14;
    void *unk18;
    u8 pad1C[0x14];
    u8 *unk30;
    u8 pad34[8];
    u8 *unk3C;
    u8 *unk40;
    u8 pad44[0x19];
    u8 unk5D[6];
    u8 pad63[0x8D];
} padPort;

extern s32 D_800C39D4;
extern s32 D_800C39E8;
extern void *D_800C399C;
extern void *D_800C39A0;
extern void *D_800C39A4;
extern void *D_800C39A8;
extern void *D_800C39AC;
extern void *D_800C39B0;
extern void *D_800C39C0;
extern void *D_800C39D0;
extern u8 D_800C40D8[];
extern u8 D_800C4120[];
extern padPort D_800C4168[2];
extern void func_800982D4(void);
extern void func_80098864(void *, s32);
extern void func_8009624C(void);
extern void func_80097E3C(void);
extern void func_80097DD4(void);
extern void func_80097F40(void);
extern void updatePadActuators(void);
extern void func_80098278(void);
extern void func_800982B0(void);
extern void func_80097F30(void);

void func_80097C74(u8 *pad1, u8 *pad2)
{
    s32 i;
    padPort *port;

    D_800C39D4 = 0;
    D_800C39E8 = 0;
    func_800982D4();
    D_800C39D0 = (void *)D_800C4168;
    D_800C399C = (void *)func_80097E3C;
    D_800C39A0 = (void *)func_80097DD4;
    D_800C39A4 = (void *)func_80097F40;
    D_800C39A8 = (void *)updatePadActuators;
    D_800C39AC = (void *)func_80098278;
    D_800C39B0 = (void *)func_800982B0;
    D_800C39C0 = (void *)func_80097F30;
    func_80098864((void *)D_800C4168, 0x1E0);
    D_800C4168[0].unk30 = pad1;
    D_800C4168[1].unk30 = pad2;
    for (i = 0, port = D_800C4168; i < 2; ++i, ++port) {
        int j;
        u8 *slot;
        port->unk0C = NULL;
        port->unk10 = port;
        port->unk30[0] = 0xFF;
        port->unk30[1] = 0;
        port->unk3C = &D_800C40D8[i * 0x23];
        port->unk40 = &D_800C4120[i * 0x23];
        slot = port->unk5D;
        for (j = 0; j < 6; ++j) {
            *slot++ = 0xFF;
        }
    }
    func_8009624C();
    D_800C39D4 = 1;
    empty_barrier();
}
