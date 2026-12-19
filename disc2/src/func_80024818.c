/* identical to func_80024818 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Routine2;
    u8 pad03[0x0F];
    u16 f12;
    u8 pad14[4];
    u16 Be_flg;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[3];
    s16 DirY;
    u8 pad24[8];
    s16 f2C;
    u16 f2E;
    u8 pad30[0x0A];
    u16 Mag;
    u8 pad3C[0x30];
    s32 f6C;
} W24818;

extern W24818 *D_800DCB88;
s32 func_80015FE8(W24818 *arg0);
s32 func_8001CBE8(u32 arg0, s16 arg1, void *arg2, void *arg3);

void func_80024818(void) {
    s32 var;
    W24818 *self;
    W24818 *self2;

    var = D_800DCB88->f1E & 0xF8;
    switch (D_800DCB88->Routine2) {
    case 0:
        self = D_800DCB88;
        self->Routine2 = 1;
        self->Be_flg = 0x8002;
        D_800DCB88->f12 = D_800DCB88->f2E;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag * 180 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        D_800DCB88->f2E = D_800DCB88->f2E - D_800DCB88->Mag * 300 / 4096;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag * 150 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        D_800DCB88->f2E = D_800DCB88->f2E - D_800DCB88->Mag * 290 / 4096;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag * 120 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        break;
    case 1:
        D_800DCB88->Routine2 = 2;
        D_800DCB88->f2E = D_800DCB88->f2E - D_800DCB88->Mag * 260 / 4096;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag * 115 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        D_800DCB88->f2E = D_800DCB88->f2E - D_800DCB88->Mag * 230 / 4096;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        break;
    case 2:
        D_800DCB88->Routine2 = 3;
        D_800DCB88->f2E = D_800DCB88->f2E - D_800DCB88->Mag * 190 / 4096;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag * 90 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        break;
    case 3:
        D_800DCB88->Routine2 = 4;
        D_800DCB88->f2E = D_800DCB88->f2E + D_800DCB88->Mag * 190 / 4096;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag * 90 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        D_800DCB88->f2E = D_800DCB88->f2E + D_800DCB88->Mag * 230 / 4096;
        func_8001CBE8(0x1A000000 | ((var | 1) << 16) | D_800DCB88->Mag * 105 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
        break;
    case 4:
        {
            u8 var4;

            var4 = (u8)var;
            D_800DCB88->f2E = D_800DCB88->f2E + D_800DCB88->Mag * 260 / 4096;
            func_8001CBE8(0x1A000000 | ((var4 + 1) << 16) | D_800DCB88->Mag * 110 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
            D_800DCB88->f2E = D_800DCB88->f2E + D_800DCB88->Mag * 290 / 4096;
            func_8001CBE8(0x1A000000 | ((var4 + 1) << 16) | D_800DCB88->Mag * 140 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
            D_800DCB88->f2E = D_800DCB88->f2E + D_800DCB88->Mag * 300 / 4096;
            func_8001CBE8(0x1A000000 | ((var4 + 1) << 16) | D_800DCB88->Mag * 170 / 100, (s16)(D_800DCB88->DirY + (func_80015FE8(D_800DCB88) % 30) * 400), (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
            func_8001CBE8(0x1A000000 | ((var4 + 4) << 16) | D_800DCB88->Mag, (s16)D_800DCB88->DirY, (void *)D_800DCB88->f6C, &D_800DCB88->f2C);
            self2 = D_800DCB88;
            self2->Routine1 = 0;
            self2->Routine0 = 0;
            self2->Be_flg = 0;
        }
        break;
    }
}
