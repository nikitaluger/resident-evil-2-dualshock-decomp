/* identical to func_80088E64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char u_char;
typedef struct { u_char minute; u_char second; u_char sector; u_char track; } CdlLOC;
typedef struct { u16 id; u16 type; u16 secCount; u16 nSectors; u32 frameCount; u32 frameSize; u16 width; u16 height; u32 dummy1; u32 dummy2; CdlLOC loc; } StHEADER;
#define CdlDiskError 0x05
extern volatile u16 *D_800C3D20;
extern volatile s32 *D_800AD118;
extern volatile s32 *D_800AD11C;
extern volatile s32 *D_800AD128;
extern volatile s32 *D_800AD138;
extern s32 D_800AD150;
extern s32 D_800CBBDC;
extern s16 D_800D4C1C;
extern s32 D_800D4C20;
extern s32 D_800D4C24;
extern void (*D_800D51D4)(void);
extern s32 D_800D5220;
extern s32 D_800D6BF0;
extern s32 D_800D6BF4;
extern s32 D_800D7808;
extern s32 D_800DBB48;
extern s32 D_800DF2F4;
extern s32 D_800EA1E4;
extern s32 D_800EA1E8;
extern s32 D_800EAD2C;
extern u32 D_800EAD34;
extern s32 D_800EAD48;
extern u16 *D_800EAD50;
extern StHEADER *D_800EAD54;
extern s32 D_800EAE54;
extern volatile u8 *D_800AD108;
extern volatile u8 *D_800AD110;
extern volatile u8 *D_800AD114;
extern volatile s32 *D_800AD164;
extern volatile u8 *D_800AD168;
extern s32 func_80086DC4(s32, void *);
extern int func_80088CFC(s32, u32);
extern void func_8008978C(s32*, void*, u32, u32);
extern void func_800897C0(s32, void*, u32, u32, u32, u_char, u32);
extern void func_8008997C(void);
void func_80088E1C(void) {
    volatile s16 subroutine_arg8[4];
    CdlLOC loc;
    u_char result[8];
    u32* var_a1;
    s32 var_t0;
    u32* var_a0;
    u32 var_v1_2;
    u32 var_v1_3;
    u8* var_v1;

    if (D_800DBB48 == 1) {
        return;
    }
    if ((D_800D4C20 != 0) && (*D_800AD128 & 0x01000000)) {
        D_800D5220 = 1;
        if (D_800EAD2C != 0) {
            D_800DF2F4++;
        }
        D_800AD150 = 1;
        return;
    }
    if (func_80086DC4(1, result) == CdlDiskError) {
        return;
    }
    subroutine_arg8[1] = result[0];
    subroutine_arg8[2] = result[1];
    if (subroutine_arg8[1] & 4) {
        D_800AD150 = 3;
        return;
    }
    D_800C3D20 = (u16*)&D_800EAD54[D_800EA1E4];
    if (D_800C3D20[0] != 0) {
        if (D_800EAD2C != 0) {
            D_800DF2F4++;
        }
        D_800AD150 = 4;
        return;
    }
    *D_800AD108 = 0;
    *D_800AD114 = 0;
    *D_800AD108 = 0;
    *D_800AD114 = 0x80;
    *D_800AD118 = 0x20943;
    *D_800AD11C = 0x1323;
    if (D_800D4C24 == 0) {
        var_v1 = (u8*)&loc;
        do {
            *var_v1++ = *D_800AD110;
        } while (var_v1 < (u8*)(&loc + 1));
        for (var_v1_2 = 0; var_v1_2 < 8; var_v1_2++) {
            *D_800AD110;
        }
    }
    var_t0 = 0x11000000;
    if (D_800EAD2C != 0) {
        func_8008978C(D_800C3D20, D_800EAD2C + (D_800DF2F4 << 0xB), 8, 0);
    } else {
        func_800897C0(3, D_800C3D20, 0, 8, var_t0, 0, 0);
    }
    while (*D_800AD138 & 0x01000000) {
    }
    ((StHEADER*)D_800C3D20)->loc = loc;
    *D_800AD118 = 0x20843;
    *D_800AD11C = 0x1325;
    if ((D_800EAD48 == 1) && (D_800D6BF4 != 0)) {
        if (D_800D6BF4 != D_800C3D20[4]) {
            D_800C3D20[0] = 0;
            if (D_800EAD2C != 0) {
                D_800DF2F4++;
            }
            return;
        }
        D_800EAD48 = 0;
    }
    if ((D_800C3D20[0] != 0x160) ||
        (((D_800C3D20[1] >> 0xA) & 0x1F) != D_800D7808)) {
        if (D_800EAD2C != 0) {
            D_800DF2F4 = 0;
        } else {
            D_800C3D20[0];
        }
        D_800AD150 = 5;
        D_800C3D20[0] = 0;
        return;
    }
    if ((D_800D4C1C != D_800C3D20[2]) ||
        ((D_800CBBDC != 0) && (D_800CBBDC != D_800C3D20[4]))) {
        D_800CBBDC = 0;
        D_800D4C1C = 0;
        func_80088CFC(D_800EA1E8, D_800EA1E4 - D_800EA1E8);
        D_800EA1E4 = D_800EA1E8;
        D_800C3D20[0] = 0;
        if (D_800EAD2C != 0) {
            D_800DF2F4++;
        }
        D_800AD150 = 6;
        return;
    }
    if (D_800C3D20[2] == 0) {
        D_800D4C1C = 0;
        D_800CBBDC = D_800C3D20[4];
        if ((D_800EAD34 != 0) && (D_800CBBDC >= D_800EAD34)) {
            D_800CBBDC = 0;
            D_800D4C1C = 0;
            func_80088CFC(D_800EA1E8, D_800EA1E4 - D_800EA1E8);
            D_800EA1E4 = D_800EA1E8;
            D_800C3D20[0] = 0;
            D_800EAD48 = 1;
            if (D_800D51D4 != NULL) {
                D_800D51D4();
            }
            if (D_800EAD2C != 0) {
                D_800DF2F4++;
            }
            D_800AD150 = 7;
            return;
        }
        if ((u32)(D_800EAE54 - D_800EA1E4 - 1) < D_800C3D20[3]) {
            if (D_800EAD34 == 0) {
                D_800C3D20[0] = 1;
                D_800EAD48 = 1;
                if (D_800D51D4 != NULL) {
                    D_800D51D4();
                }
                if (D_800EAD2C != 0) {
                    D_800DF2F4++;
                }
                D_800AD150 = 8;
                return;
            }
            if ((s16)D_800EAD54->id != 0) {
                D_800C3D20[0] = 0;
                if (D_800EAD2C != 0) {
                    D_800DF2F4++;
                }
                D_800AD150 = 9;
                return;
            }
            D_800C3D20[0] = 1;
            var_a1 = D_800EAD54;
            var_a0 = D_800C3D20;
            D_800EA1E4 = 0;
            for (var_v1_3 = 0; var_v1_3 < 8; var_v1_3++) {
                *var_a1++ = *var_a0++;
            }
            D_800C3D20 = D_800EAD54;
        }
        D_800EA1E8 = D_800EA1E4;
    }
    D_800AD150 = 10;
    D_800D4C1C++;
    D_800EAD50 = &D_800EAD54[D_800EAE54] + (D_800EA1E4 * 0x3F);

    if (D_800D4C20 != 0) {
        var_t0 = 0x11000000;
        *D_800AD118 = 0x20943;
        *D_800AD11C = 0x1323;
    } else {
        *D_800AD118 = 0x21020843;
        var_t0 = 0x11400100;
    }
    if ((D_800C3D20[3] - 1) == D_800C3D20[2]) {
        D_800DBB48 = 1;
        if (D_800EAD2C != 0) {
            func_8008978C(
                D_800EAD50, D_800EAD2C + (D_800DF2F4 << 0xB) + 0x20, 0x1F8, 1);
            D_800DF2F4++;
        } else {
            func_800897C0(3, D_800EAD50, 0, 0x1F8, var_t0, 1, 0);
        }
        D_800D4C1C = 0;
        D_800CBBDC = 0;
        D_800D7808 = D_800D6BF0;
    } else {
        if (D_800EAD2C != 0) {
            func_8008978C(
                D_800EAD50, D_800EAD2C + (D_800DF2F4 << 0xB) + 0x20, 0x1F8, 0);
            D_800DF2F4++;
        } else {
            func_800897C0(3, D_800EAD50, 0, 0x1F8, var_t0, 0, 0);
        }
    }
    *D_800AD11C = 0x1325;
    D_800C3D20[0] = 3;
    D_800EA1E4 += 1;
    if ((D_800EAD2C != 0) && (D_800DBB48 != 0)) {
        func_8008997C();
    }
}
