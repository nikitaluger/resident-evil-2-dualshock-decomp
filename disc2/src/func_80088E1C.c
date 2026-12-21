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
extern s32 gMovieBusyFlag;
extern s16 gMovieFrameFlag;
extern s32 gMovieLoopFlag;
extern s32 D_800D4C24;
extern void (*gMovieUserParam)(void);
extern s32 D_800D5220;
extern s32 gMovieState;
extern s32 gMovieChannel;
extern s32 gMovieTimer;
extern s32 gMoviePlaying;
extern s32 D_800DF2F4;
extern s32 gMoviePlayingSlot;
extern s32 gMoviePrevSlot;
extern s32 gMovieFrameCounter;
extern u32 gMovieReleaseFlag;
extern s32 gMovieActiveFlag;
extern u16 *D_800EAD50;
extern StHEADER *gMovieSlotStatus;
extern s32 gMovieFrameBaseSlot;
extern volatile u8 *g_pCdStatus;
extern volatile u8 *D_800AD110;
extern volatile u8 *D_800AD114;
extern volatile s32 *D_800AD164;
extern volatile u8 *D_800AD168;
extern s32 func_80086DC4(s32, void *);
extern int func_80088CFC(s32, u32);
extern void func_8008978C(s32*, void*, u32, u32);
extern void dmaTransfer(s32, void*, u32, u32, u32, u_char, u32);
extern void movieSlotFinished(void);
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

    if (gMoviePlaying == 1) {
        return;
    }
    if ((gMovieLoopFlag != 0) && (*D_800AD128 & 0x01000000)) {
        D_800D5220 = 1;
        if (gMovieFrameCounter != 0) {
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
    D_800C3D20 = (u16*)&gMovieSlotStatus[gMoviePlayingSlot];
    if (D_800C3D20[0] != 0) {
        if (gMovieFrameCounter != 0) {
            D_800DF2F4++;
        }
        D_800AD150 = 4;
        return;
    }
    *g_pCdStatus = 0;
    *D_800AD114 = 0;
    *g_pCdStatus = 0;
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
    if (gMovieFrameCounter != 0) {
        func_8008978C(D_800C3D20, gMovieFrameCounter + (D_800DF2F4 << 0xB), 8, 0);
    } else {
        dmaTransfer(3, D_800C3D20, 0, 8, var_t0, 0, 0);
    }
    while (*D_800AD138 & 0x01000000) {
    }
    ((StHEADER*)D_800C3D20)->loc = loc;
    *D_800AD118 = 0x20843;
    *D_800AD11C = 0x1325;
    if ((gMovieActiveFlag == 1) && (gMovieChannel != 0)) {
        if (gMovieChannel != D_800C3D20[4]) {
            D_800C3D20[0] = 0;
            if (gMovieFrameCounter != 0) {
                D_800DF2F4++;
            }
            return;
        }
        gMovieActiveFlag = 0;
    }
    if ((D_800C3D20[0] != 0x160) ||
        (((D_800C3D20[1] >> 0xA) & 0x1F) != gMovieTimer)) {
        if (gMovieFrameCounter != 0) {
            D_800DF2F4 = 0;
        } else {
            D_800C3D20[0];
        }
        D_800AD150 = 5;
        D_800C3D20[0] = 0;
        return;
    }
    if ((gMovieFrameFlag != D_800C3D20[2]) ||
        ((gMovieBusyFlag != 0) && (gMovieBusyFlag != D_800C3D20[4]))) {
        gMovieBusyFlag = 0;
        gMovieFrameFlag = 0;
        func_80088CFC(gMoviePrevSlot, gMoviePlayingSlot - gMoviePrevSlot);
        gMoviePlayingSlot = gMoviePrevSlot;
        D_800C3D20[0] = 0;
        if (gMovieFrameCounter != 0) {
            D_800DF2F4++;
        }
        D_800AD150 = 6;
        return;
    }
    if (D_800C3D20[2] == 0) {
        gMovieFrameFlag = 0;
        gMovieBusyFlag = D_800C3D20[4];
        if ((gMovieReleaseFlag != 0) && (gMovieBusyFlag >= gMovieReleaseFlag)) {
            gMovieBusyFlag = 0;
            gMovieFrameFlag = 0;
            func_80088CFC(gMoviePrevSlot, gMoviePlayingSlot - gMoviePrevSlot);
            gMoviePlayingSlot = gMoviePrevSlot;
            D_800C3D20[0] = 0;
            gMovieActiveFlag = 1;
            if (gMovieUserParam != NULL) {
                gMovieUserParam();
            }
            if (gMovieFrameCounter != 0) {
                D_800DF2F4++;
            }
            D_800AD150 = 7;
            return;
        }
        if ((u32)(gMovieFrameBaseSlot - gMoviePlayingSlot - 1) < D_800C3D20[3]) {
            if (gMovieReleaseFlag == 0) {
                D_800C3D20[0] = 1;
                gMovieActiveFlag = 1;
                if (gMovieUserParam != NULL) {
                    gMovieUserParam();
                }
                if (gMovieFrameCounter != 0) {
                    D_800DF2F4++;
                }
                D_800AD150 = 8;
                return;
            }
            if ((s16)gMovieSlotStatus->id != 0) {
                D_800C3D20[0] = 0;
                if (gMovieFrameCounter != 0) {
                    D_800DF2F4++;
                }
                D_800AD150 = 9;
                return;
            }
            D_800C3D20[0] = 1;
            var_a1 = gMovieSlotStatus;
            var_a0 = D_800C3D20;
            gMoviePlayingSlot = 0;
            for (var_v1_3 = 0; var_v1_3 < 8; var_v1_3++) {
                *var_a1++ = *var_a0++;
            }
            D_800C3D20 = gMovieSlotStatus;
        }
        gMoviePrevSlot = gMoviePlayingSlot;
    }
    D_800AD150 = 10;
    gMovieFrameFlag++;
    D_800EAD50 = &gMovieSlotStatus[gMovieFrameBaseSlot] + (gMoviePlayingSlot * 0x3F);

    if (gMovieLoopFlag != 0) {
        var_t0 = 0x11000000;
        *D_800AD118 = 0x20943;
        *D_800AD11C = 0x1323;
    } else {
        *D_800AD118 = 0x21020843;
        var_t0 = 0x11400100;
    }
    if ((D_800C3D20[3] - 1) == D_800C3D20[2]) {
        gMoviePlaying = 1;
        if (gMovieFrameCounter != 0) {
            func_8008978C(
                D_800EAD50, gMovieFrameCounter + (D_800DF2F4 << 0xB) + 0x20, 0x1F8, 1);
            D_800DF2F4++;
        } else {
            dmaTransfer(3, D_800EAD50, 0, 0x1F8, var_t0, 1, 0);
        }
        gMovieFrameFlag = 0;
        gMovieBusyFlag = 0;
        gMovieTimer = gMovieState;
    } else {
        if (gMovieFrameCounter != 0) {
            func_8008978C(
                D_800EAD50, gMovieFrameCounter + (D_800DF2F4 << 0xB) + 0x20, 0x1F8, 0);
            D_800DF2F4++;
        } else {
            dmaTransfer(3, D_800EAD50, 0, 0x1F8, var_t0, 0, 0);
        }
    }
    *D_800AD11C = 0x1325;
    D_800C3D20[0] = 3;
    gMoviePlayingSlot += 1;
    if ((gMovieFrameCounter != 0) && (gMoviePlaying != 0)) {
        movieSlotFinished();
    }
}
