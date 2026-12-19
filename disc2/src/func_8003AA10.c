/* identical to func_8003A9F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8003B804(s32 arg0, s32 arg1);
typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 pad;
} ITEM_WORK;

u32 func_80039EF0(void);
void func_8003A6C8(s32 arg0);
void func_8003A7B0(u32 arg0);
s32 func_800398C8(u32 arg0, u32 arg1);
u32 func_8003A2B4(u32 arg0, u8 *arg1, u32 *arg2);
void func_8003B804(s32 arg0, s32 arg1);
void func_8003A684(void);
void func_8003B934(u32 arg0);
int func_800696CC(unsigned int id);
void func_80069714(void);
s32 func_8002FE54(u16 arg0, s16 arg1, s32 arg2, s32 arg3);
void func_80031FB0(s32 arg0);
void func_8005BA00(u32 arg0, s32 arg1);
void func_800772C4(s32 arg0, u32 arg1);
s32 func_80077318(s32 arg0, u32 arg1);

extern u8 D_80010BCC[];
extern u8 D_80010C00[];
extern u8 D_80010C24[];
extern u8 D_80010C48[];
extern u8 D_80010C78[];
extern u8 D_80010C7C[];
extern u8 D_80010CA8[];
extern u8 D_80010CCC[];
extern u8 D_800A3D84[];
extern u16 D_800A3E24;
extern u16 D_800A3E26;
extern u16 D_800A3E28;
extern u16 D_800A3E2A;
extern u16 D_800A3E2C;
extern u16 D_800A3E2E;
extern u16 D_800A3E30;
extern u16 D_800A3E32;
extern u16 D_800A3E34;
extern u16 D_800A3E36;
extern s32 D_800A3E38;
extern s32 D_800A3E3C;
extern u8 D_800A3E40;
extern u8 D_800C3B00;
extern s32 D_800C3B08;
extern s32 D_800C3B0C;
extern u16 D_800CE2BE;
extern s32 D_800CE2C4;
extern s32 D_800CE2E4[];
extern u8 D_800CFB34;
extern s32 D_800CFB90;
extern u8 D_800CFBAA;
extern u8 D_800D41ED;
extern u8 D_800D41EE;
extern s16 D_800D47D8[];
extern u8 D_800D480C[];
extern ITEM_WORK D_800D49F4[];
extern u8 D_800E86F4[];
extern u8 D_800E86F7;
extern u8 D_800DFBD3;
extern void *D_800EA1F4;

void func_8003AA10(void) {
    void *pCom;
    u32 var_s3;
    s32 var_s2;
    s32 var_s0;
    s32 temp_v0;
    s32 temp;
    s32 temp_a2;
    s32 *temp_v1;
    u8 *temp_s0;
    u8 *temp_a0;

    pCom = D_800EA1F4;
    if (func_80039EF0() == 0) {
        switch (D_800A3E40) {
        case 0:
            if ((D_800A3E3C != 0) && ((D_800CE2C4 & 0x1000) != 0)) {
                D_800A3E38 = 1;
            }
            break;
        case 1:
            if (D_800A3E3C != 0) {
                if ((D_800CE2BE & 0xF0) != 0) {
                    D_800A3E38 = D_800A3E40;
                }
                if ((D_800CE2BE & 0xF) != 0) {
                    D_800A3E38 = D_800A3E40;
                }
            }
            break;
        }
        if (D_800A3E38 != 0) {
            D_800C3B0C = 0;
            D_800C3B08 = 0;
        }
        var_s3 = D_800D41ED;
        switch (var_s3) {
        case 0:
            temp_v1 = D_800CE2E4;
            temp = *temp_v1;
            temp_a2 = temp + 0x53E0;
            pCom = (void *) temp;
            D_800EA1F4 = pCom;
            *temp_v1 = temp_a2;
            func_8003B804(D_800CFB34 >> 4, 1);
            temp_v0 = func_800696CC(0x35);
            D_800C3B00 = temp_v0;
            if ((s8) temp_v0 < 0) {
                temp_v0 = func_800696CC(0x35);
                D_800C3B00 = temp_v0;
            }
            D_800A3E3C = 0;
            D_800A3E38 = 0;
            D_800D41ED = 1;
        case 1:
            D_800C3B0C = (s32) (D_800A3D84 + D_800A3E24);
            func_8003A2B4(1, D_80010BCC, (u32 *) &D_800A3E3C);
            if ((D_800A3E3C & D_800A3E38) != 0) {
                D_800D41ED = 2;
            }
            break;
        case 2:
            if (func_80077318((s32) D_800D480C, 0x46) != 0) {
                D_800C3B08 = (s32) (D_800A3D84 + D_800A3E26);
                D_800C3B0C = (s32) (D_800A3D84 + D_800A3E28);
                func_8003A2B4(1, D_80010C00, (u32 *) &D_800A3E3C);
                if ((D_800A3E3C & D_800A3E38) != 0) {
                    D_800D41ED = 0xB;
                }
            } else {
                D_800C3B08 = (s32) (D_800A3D84 + D_800A3E2A);
                D_800C3B0C = (s32) (D_800A3D84 + D_800A3E2C);
                func_8003A2B4(1, D_80010C24, (u32 *) &D_800A3E3C);
                if ((D_800A3E3C & D_800A3E38) != 0) {
                    D_800D41ED = 3;
                }
            }
            break;
        case 3:
            D_800C3B08 = (s32) (D_800A3D84 + D_800A3E2E);
            D_800C3B0C = (s32) (D_800A3D84 + D_800A3E30);
            func_8003A2B4(1, D_80010C48, (u32 *) &D_800A3E3C);
            if ((D_800A3E3C & D_800A3E38) != 0) {
                if (func_80077318((s32) D_800D480C, 0x46) != 0) {
                    D_800D41ED = 0xB;
                } else {
                    D_800D41ED = 4;
                }
            }
            break;
        case 4:
            temp_v0 = func_800696CC(0x35);
            if (temp_v0 >= 0) {
                D_800E86F7 = 0x35;
                func_8002FE54(0, 0x100, 7, (s32) 0xFF000000U);
            } else {
                D_800D41ED = 0xB;
            }
            D_800D41ED = 5;
            break;
        case 5:
            temp_s0 = D_800E86F4;
            if ((temp_s0[0] & 0x80) == 0) {
                if (func_800696CC(0x35) >= 0) {
                    if ((temp_s0[0] & 1) == 0) {
                        func_800772C4((s32) D_800D480C, 0x46);
                        temp_v0 = func_800696CC(0x35);
                        D_800D49F4[temp_v0].Id = 0;
                        D_800D49F4[temp_v0].Num = 0;
                        D_800D49F4[temp_v0].Size = 0;
                        func_80069714();
                        D_800D41ED = 6;
                    } else {
                        func_8003A2B4(0, D_80010C78, (u32 *) &D_800A3E3C);
                        func_8003A684();
                        D_800D41ED = 0xB;
                    }
                } else {
                    D_800D41ED = 0xB;
                    func_8003A2B4(0, D_80010C78, (u32 *) &D_800A3E3C);
                }
            }
            break;
        case 6:
            D_800C3B0C = (s32) (D_800A3D84 + D_800A3E32);
            func_8003A2B4(1, D_80010C7C, (u32 *) &D_800A3E3C);
            if (D_800A3E3C != 0) {
                D_800D41ED = 7;
            }
            break;
        case 7:
            temp_a0 = (u8 *) D_800D47D8;
            var_s2 = *(s16 *) temp_a0;
            if (((D_800CFB90 & 0x40000000) == 0) || (func_80077318((s32) (temp_a0 + 0x214), 0x11) == 0)) {
                D_800CFBAA = 9;
                D_800DFBD3 = 1;
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    func_80031FB0(1);
                }
                func_8005BA00(0x02120000U, 0);
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    func_80031FB0(1);
                }
            }
            D_800CFBAA = 2;
            D_800DFBD3 = 1;
            for (var_s0 = 0; var_s0 < 60; var_s0++) {
                func_80031FB0(1);
            }
            func_8005BA00(0x02120000U, 0);
            for (var_s0 = 0; var_s0 < 60; var_s0++) {
                func_80031FB0(1);
            }
            if ((D_800CFB90 & 0x40000000) != 0) {
                D_800CFBAA = 0xC;
                D_800DFBD3 = 1;
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    func_80031FB0(1);
                }
                func_8005BA00(0x02120000U, 0);
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    func_80031FB0(1);
                }
            }
            D_800DFBD3 = 1;
            D_800CFBAA = var_s2;
            D_800D41ED = 8;
            break;
        case 8:
            D_800C3B0C = (s32) (D_800A3D84 + D_800A3E34);
            func_8003A2B4(1, D_80010CA8, (u32 *) &D_800A3E3C);
            if ((D_800A3E3C & D_800A3E38) != 0) {
                D_800D41ED = 0xB;
            }
            break;
        case 9:
            D_800C3B0C = (s32) (D_800A3D84 + D_800A3E36);
            func_8003A2B4(1, D_80010CCC, (u32 *) &D_800A3E3C);
            D_800A3E40 = 1;
            if ((D_800A3E3C & D_800A3E38) != 0) {
                func_8003A684();
                D_800D41ED = 0xB;
                D_800A3E40 = 0;
            }
            break;
        case 10:
            if (func_800398C8(0, 2) != 0) {
                func_8003A684();
                D_800D41EE = 2;
                D_800D41ED = 0xB;
            }
            break;
        case 11:
            func_8003B934(1);
            return;
        default:
            break;
        }
        if (*(u8 *) ((u8 *) pCom + 0x2D9) == 1) {
            *(u8 *) ((u8 *) pCom + 0x2D9) = 0;
            D_800D41ED = 0xB;
        }
    }
    if (((D_800A3E38 & D_800A3E3C) != 0) || (var_s3 != D_800D41ED)) {
        D_800A3E3C = 0;
        D_800A3E38 = 0;
        D_800C3B0C = 0;
        D_800C3B08 = 0;
    }
    func_8003A6C8(1);
    func_8003A7B0(0x16C);
}
