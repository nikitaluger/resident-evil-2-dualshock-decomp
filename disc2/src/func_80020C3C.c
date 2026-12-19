/* identical to func_80020C3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char field2;
    unsigned char pad3[8];
    unsigned char fieldB;
    short fieldC;
    short fieldE;
    unsigned char pad10[2];
    unsigned short field12;
    unsigned char pad14[4];
    unsigned short Be_flg;
    unsigned char pad1A[4];
    unsigned char field1E;
    unsigned char pad1F[3];
    short DirY;
    unsigned char pad24[0x10];
    short Pos_x;
    short Pos_y;
    short Pos_z;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern u8 D_80010918[];

void func_8005BA00(s32 arg0, s32 *arg1);
void func_80047098(s32 *arg0, s16 arg1, u8 *arg2, u32 arg3);
extern u8 D_8009DB00[];
void func_8001CBE8(u32 arg0, s32 arg1, u8 *arg2, void *arg3);

void func_80020C3C(void) {
    s32 sp10[3];
    u8 local[16];
    s32 s1;
    s32 s0;
    s32 s2;
    s32 tmp;

    __builtin_memcpy(local, D_80010918, 16);

    switch (D_800DCB88->field12) {
    case 0:
        tmp = D_800DCB88->field1E; sp10[0] = D_800DCB88->Pos_x;
        sp10[1] = D_800DCB88->Pos_y;
        sp10[2] = D_800DCB88->Pos_z;
        D_800DCB88->Be_flg = 0x8400;
        tmp = tmp - 0xC;
        D_800DCB88->Routine0 = 0;
        D_800DCB88->Routine1 = 0x2F;
        s1 = (tmp * 5) << 9;
        if (D_800DCB88->field1E == 0xC) {
            func_8005BA00(0x01110001, sp10);
            func_80047098(sp10, D_800DCB88->DirY, &local[D_800DCB88->field1E * 8 - 0x60], 0x10020009);
            sp10[1] += 0x384;
            func_80047098(sp10, D_800DCB88->DirY, &local[D_800DCB88->field1E * 8 - 0x60], 0x10020009);
        } else {
            func_8005BA00(0x01140001, sp10);
        }
        if (D_800DCB88->fieldB == 0xFF) {
            D_800DCB88->Pos_y -= 0x1D6;
        }
        s0 = s1 & 0xFFFF;
        s2 = s0 + 0x1700;
        func_8001CBE8(0x031F0000 | s2, 0, D_8009DB00, &D_800DCB88->Pos_x);
        func_8001CBE8(0x040C0000 | (s0 + 0x1F00), 0, D_8009DB00, &D_800DCB88->Pos_x);
        func_8001CBE8(0x041D0000 | s2, 0, D_8009DB00, &D_800DCB88->Pos_x);
        D_800DCB88->field12 = 1;
        break;
    case 1:
        D_800DCB88->field12 = 2;
        break;
    case 2:
        D_800DCB88->field12 = 3;
        break;
    case 3:
        D_800DCB88->field12 = 4;
        break;
    case 4:
        if (D_800DCB88->fieldB == 0xFF) {
            D_800DCB88->Pos_y -= 0x258;
        }
        func_8001CBE8(0x04152700, 0, D_8009DB00, &D_800DCB88->Pos_x);
        D_800DCB88->Be_flg = D_800DCB88->Routine0 = D_800DCB88->Routine1 = 0;
        break;
    }
}
