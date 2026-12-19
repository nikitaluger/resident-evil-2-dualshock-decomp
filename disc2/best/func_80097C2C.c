/* identical to func_80097C74 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 D_800C3990;
extern s32 D_800C39A4;
extern void *D_800C3958;
extern void *D_800C395C;
extern void *D_800C3960;
extern void *D_800C3964;
extern void *D_800C3968;
extern void *D_800C396C;
extern void *D_800C397C;
extern void *D_800C398C;
extern u8 D_800C4090[];
extern u8 D_800C40D8[];
extern padPort D_800C4120[2];
extern void func_8009828C(void);
extern void func_8009881C(void *, s32);
extern void func_80096204(void);
extern void func_80097DF4(void);
extern void func_80097D8C(void);
extern void func_80097EF8(void);
extern void func_80097FB4(void);
extern void func_80098230(void);
extern void func_80098268(void);
extern void func_80097EE8(void);

void func_80097C2C(u8 *pad1, u8 *pad2)
{
    s32 i;
    padPort *port;

    D_800C3990 = 0;
    D_800C39A4 = 0;
    func_8009828C();
    D_800C398C = (void *)D_800C4120;
    D_800C3958 = (void *)func_80097DF4;
    D_800C395C = (void *)func_80097D8C;
    D_800C3960 = (void *)func_80097EF8;
    D_800C3964 = (void *)func_80097FB4;
    D_800C3968 = (void *)func_80098230;
    D_800C396C = (void *)func_80098268;
    D_800C397C = (void *)func_80097EE8;
    func_8009881C((void *)D_800C4120, 0x1E0);
    D_800C4120[0].unk30 = pad1;
    D_800C4120[1].unk30 = pad2;
    for (i = 0, port = D_800C4120; i < 2; ++i, ++port) {
        int j;
        u8 *slot;
        port->unk0C = NULL;
        port->unk10 = port;
        port->unk30[0] = 0xFF;
        port->unk30[1] = 0;
        port->unk3C = &D_800C4090[i * 0x23];
        port->unk40 = &D_800C40D8[i * 0x23];
        slot = port->unk5D;
        for (j = 0; j < 6; ++j) {
            *slot++ = 0xFF;
        }
    }
    func_80096204();
    D_800C3990 = 1;
    empty_barrier();
}
