typedef unsigned char u_char;
typedef struct { u_char minute; u_char second; u_char sector; u_char track; } CdlLOC;
typedef struct { u16 id; u16 type; u16 secCount; u16 nSectors; u32 frameCount; u32 frameSize; u16 width; u16 height; u32 dummy1; u32 dummy2; CdlLOC loc; } StHEADER;
#define CdlDiskError 0x05
extern volatile u16 *D_800C3D68;
extern volatile s32 *D_800AD15C;
extern volatile s32 *D_800AD160;
extern volatile s32 *D_800AD16C;
extern volatile s32 *D_800AD17C;
extern s32 D_800AD194;
extern s32 D_800CBC24;
extern s16 D_800D4C64;
extern s32 D_800D4C68;
extern s32 D_800D4C6C;
extern void (*D_800D521C)(void);
extern s32 D_800D5268;
extern s32 D_800D6C38;
extern s32 D_800D6C3C;
extern s32 D_800D7850;
extern s32 D_800DBB90;
extern s32 D_800DF33C;
extern s32 D_800EA22C;
extern s32 D_800EA230;
extern s32 D_800EAD74;
extern u32 D_800EAD7C;
extern s32 D_800EAD90;
extern u16 *D_800EAD98;
extern StHEADER *D_800EAD9C;
extern s32 D_800EAE9C;
extern volatile u8 *gCdStatusReg;
extern volatile u8 *D_800AD154;
extern volatile u8 *D_800AD158;
extern volatile s32 *gDmaControl;
extern volatile u8 *gDmaInterrupt;
extern s32 func_80086E0C(s32, void *);
extern int func_80088D44(s32, u32);
extern void func_800897D4(s32*, void*, u32, u32);
extern void startDmaTransfer(s32, void*, u32, u32, u32, u_char, u32);
extern void func_800899C4(void);
void func_80088E64(void) {
    volatile s16 subroutine_arg8[4];
    CdlLOC loc;
    u_char result[8];
    u32* var_a1;
    s32 var_t0;
    u32* var_a0;
    u32 var_v1_2;
    u32 var_v1_3;
    u8* var_v1;

    if (D_800DBB90 == 1) {
        return;
    }
    if ((D_800D4C68 != 0) && (*D_800AD16C & 0x01000000)) {
        D_800D5268 = 1;
        if (D_800EAD74 != 0) {
            D_800DF33C++;
        }
        D_800AD194 = 1;
        return;
    }
    if (func_80086E0C(1, result) == CdlDiskError) {
        return;
    }
    subroutine_arg8[1] = result[0];
    subroutine_arg8[2] = result[1];
    if (subroutine_arg8[1] & 4) {
        D_800AD194 = 3;
        return;
    }
    D_800C3D68 = (u16*)&D_800EAD9C[D_800EA22C];
    if (D_800C3D68[0] != 0) {
        if (D_800EAD74 != 0) {
            D_800DF33C++;
        }
        D_800AD194 = 4;
        return;
    }
    *gCdStatusReg = 0;
    *D_800AD158 = 0;
    *gCdStatusReg = 0;
    *D_800AD158 = 0x80;
    *D_800AD15C = 0x20943;
    *D_800AD160 = 0x1323;
    if (D_800D4C6C == 0) {
        var_v1 = (u8*)&loc;
        do {
            *var_v1++ = *D_800AD154;
        } while (var_v1 < (u8*)(&loc + 1));
        for (var_v1_2 = 0; var_v1_2 < 8; var_v1_2++) {
            *D_800AD154;
        }
    }
    var_t0 = 0x11000000;
    if (D_800EAD74 != 0) {
        func_800897D4(D_800C3D68, D_800EAD74 + (D_800DF33C << 0xB), 8, 0);
    } else {
        startDmaTransfer(3, D_800C3D68, 0, 8, var_t0, 0, 0);
    }
    while (*D_800AD17C & 0x01000000) {
    }
    ((StHEADER*)D_800C3D68)->loc = loc;
    *D_800AD15C = 0x20843;
    *D_800AD160 = 0x1325;
    if ((D_800EAD90 == 1) && (D_800D6C3C != 0)) {
        if (D_800D6C3C != D_800C3D68[4]) {
            D_800C3D68[0] = 0;
            if (D_800EAD74 != 0) {
                D_800DF33C++;
            }
            return;
        }
        D_800EAD90 = 0;
    }
    if ((D_800C3D68[0] != 0x160) ||
        (((D_800C3D68[1] >> 0xA) & 0x1F) != D_800D7850)) {
        if (D_800EAD74 != 0) {
            D_800DF33C = 0;
        } else {
            D_800C3D68[0];
        }
        D_800AD194 = 5;
        D_800C3D68[0] = 0;
        return;
    }
    if ((D_800D4C64 != D_800C3D68[2]) ||
        ((D_800CBC24 != 0) && (D_800CBC24 != D_800C3D68[4]))) {
        D_800CBC24 = 0;
        D_800D4C64 = 0;
        func_80088D44(D_800EA230, D_800EA22C - D_800EA230);
        D_800EA22C = D_800EA230;
        D_800C3D68[0] = 0;
        if (D_800EAD74 != 0) {
            D_800DF33C++;
        }
        D_800AD194 = 6;
        return;
    }
    if (D_800C3D68[2] == 0) {
        D_800D4C64 = 0;
        D_800CBC24 = D_800C3D68[4];
        if ((D_800EAD7C != 0) && (D_800CBC24 >= D_800EAD7C)) {
            D_800CBC24 = 0;
            D_800D4C64 = 0;
            func_80088D44(D_800EA230, D_800EA22C - D_800EA230);
            D_800EA22C = D_800EA230;
            D_800C3D68[0] = 0;
            D_800EAD90 = 1;
            if (D_800D521C != NULL) {
                D_800D521C();
            }
            if (D_800EAD74 != 0) {
                D_800DF33C++;
            }
            D_800AD194 = 7;
            return;
        }
        if ((u32)(D_800EAE9C - D_800EA22C - 1) < D_800C3D68[3]) {
            if (D_800EAD7C == 0) {
                D_800C3D68[0] = 1;
                D_800EAD90 = 1;
                if (D_800D521C != NULL) {
                    D_800D521C();
                }
                if (D_800EAD74 != 0) {
                    D_800DF33C++;
                }
                D_800AD194 = 8;
                return;
            }
            if ((s16)D_800EAD9C->id != 0) {
                D_800C3D68[0] = 0;
                if (D_800EAD74 != 0) {
                    D_800DF33C++;
                }
                D_800AD194 = 9;
                return;
            }
            D_800C3D68[0] = 1;
            var_a1 = D_800EAD9C;
            var_a0 = D_800C3D68;
            D_800EA22C = 0;
            for (var_v1_3 = 0; var_v1_3 < 8; var_v1_3++) {
                *var_a1++ = *var_a0++;
            }
            D_800C3D68 = D_800EAD9C;
        }
        D_800EA230 = D_800EA22C;
    }
    D_800AD194 = 10;
    D_800D4C64++;
    D_800EAD98 = &D_800EAD9C[D_800EAE9C] + (D_800EA22C * 0x3F);

    if (D_800D4C68 != 0) {
        var_t0 = 0x11000000;
        *D_800AD15C = 0x20943;
        *D_800AD160 = 0x1323;
    } else {
        *D_800AD15C = 0x21020843;
        var_t0 = 0x11400100;
    }
    if ((D_800C3D68[3] - 1) == D_800C3D68[2]) {
        D_800DBB90 = 1;
        if (D_800EAD74 != 0) {
            func_800897D4(
                D_800EAD98, D_800EAD74 + (D_800DF33C << 0xB) + 0x20, 0x1F8, 1);
            D_800DF33C++;
        } else {
            startDmaTransfer(3, D_800EAD98, 0, 0x1F8, var_t0, 1, 0);
        }
        D_800D4C64 = 0;
        D_800CBC24 = 0;
        D_800D7850 = D_800D6C38;
    } else {
        if (D_800EAD74 != 0) {
            func_800897D4(
                D_800EAD98, D_800EAD74 + (D_800DF33C << 0xB) + 0x20, 0x1F8, 0);
            D_800DF33C++;
        } else {
            startDmaTransfer(3, D_800EAD98, 0, 0x1F8, var_t0, 0, 0);
        }
    }
    *D_800AD160 = 0x1325;
    D_800C3D68[0] = 3;
    D_800EA22C += 1;
    if ((D_800EAD74 != 0) && (D_800DBB90 != 0)) {
        func_800899C4();
    }
}
