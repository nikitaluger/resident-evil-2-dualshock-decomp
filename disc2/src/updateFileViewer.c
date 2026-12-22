/* identical to func_8007274C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct P8007274C {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0xD];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[1];
    u8 f15;
    u8 pad16[0x12];
    u8 f28;
    u8 f29;
    u8 pad2A[0x32];
    u16 f5C;
} P8007274C;

typedef struct T800AA144 {
    u16 f0;
    u16 f2;
} T800AA144;

extern P8007274C gStatusWork;
extern u8 gGpuWork;
extern u8 fileScreenStep;
extern s32 gSysFlag;
extern u16 gSpriteTexPage;
extern u8 gItemUseFlags;
extern u8 *g_pAotData;
extern u8 gStageNo[];
extern u8 g_fileSlot[];
extern T800AA144 gFileData[];
extern u8 gFileViewerSlideOffsets[];
extern u8 D_800A9CA3[];
extern u8 D_800D0300[];

s32 getTaskStatus(s32 arg0);
void setBitFlag(s32 arg0, u32 arg1);
void drawFileViewer(void);
void startMessage(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void soundEffect(u32 arg0, u32 arg1);
void startTaskSlot(u32 arg0, void *arg1);
void loadTimImage(void *arg0);
void espKillWorkById(u32 arg0, u32 arg1, void *arg2);
void readFilePage(void);

/**
 * Updates the file viewer: browses the file list, turns pages with a short eased animation and plays
 * the matching cursor/page sounds.
 */
void updateFileViewer(void) {
    P8007274C *status;
    u8 *globalWork;
    u8 *spuSeq;
    u8 *spuCtrl;
    u8 *a0p;
    u32 pageMax;
    u8 prevStep;
    u32 step;
    u8 voiceIndex;
    u8 voiceFlags;
    u8 fadeDelta;
    u32 f5cv;
    u32 st408;

    globalWork = &gGpuWork;
    status = &gStatusWork;
    switch (fileScreenStep) {
    case 0:
        pageMax = gFileData[g_fileSlot[status->f11 * 8 + status->f12]].f0;
        if (status->f29 != 0) {
            if (status->f28 < 0xA) {
                status->f29 = 0;
            }
            status->f28 = status->f28 - 2;
        } else {
            if (status->f28 >= 0x51) {
                status->f29 = 1;
            }
            status->f28 = status->f28 + 2;
        }
        if ((*(u32 *)(globalWork + 0x2128) & 0x2000) != 0) {
            status->f02 = 6;
            startMessage(0xAF0010, 0xE400, 10, 0);
            soundEffect(0x4050000, 0);
            goto end724;
        }
        if (gSysFlag >= 0) {
            goto end724;
        }
        if ((*(u16 *)(globalWork + 0x211C) & 0xA000) == 0) {
            goto end724;
        }
        if ((*(u16 *)(globalWork + 0x211C) & 0x2000) != 0) {
            if (status->f13 < pageMax) {
                status->f13 = status->f13 + 1;
                status->f02 = 2;
                goto shared408;
            }
            status->f02 = 1;
            soundEffect(0x4040000, 0);
        }
        if ((*(u16 *)(globalWork + 0x211C) & 0x8000) != 0) {
            if (status->f13 != 0) {
                status->f13 = status->f13 - 1;
                status->f02 = 4;
            } else {
                goto end724;
            }
        } else {
            goto end724;
        }
    shared408:
        soundEffect(0x4080000, 0);
        status->f15 = 1;
        startTaskSlot(2, (void *)readFilePage);
        goto end724;
    case 1:
        if (gSysFlag < 0) {
            if ((*(u16 *)(globalWork + 0x211C) & 0x8000) != 0) {
                status->f02 = 0;
                status->f29 = 0;
                status->f28 = 2;
            }
        }
        if ((*(u32 *)(globalWork + 0x2128) & 0x3000) != 0) {
            status->f02 = 6;
            startMessage(0xAF0010, 0xE400, 10, 0);
            soundEffect(0x4060000, 0);
        }
        goto end724;
    case 2:
    case 3:
        prevStep = status->f03;
        step = prevStep + 1;
        status->f03 = step;
        if (prevStep < 0xB) {
            goto less2;
        }
        if (status->f02 != 2) {
            goto reset0;
        }
        if (getTaskStatus(2) != 0) {
            goto fail;
        }
        gSpriteTexPage = 0xA17;
        loadTimImage((void *)0x801A0000);
        status->f5C = 0x138;
        status->f02 = 3;
        goto reset;
    less2:
        if (status->f02 == 2) {
            fadeDelta = gFileViewerSlideOffsets[step & 0xFF];
        } else {
            fadeDelta = *(u8 *)((u8 *)D_800A9CA3 - (step & 0xFF));
        }
        status->f5C = status->f5C - fadeDelta;
        goto end724;
    case 4:
    case 5:
        prevStep = status->f03;
        step = prevStep + 1;
        status->f03 = step;
        if (prevStep < 0xB) {
            goto less4;
        }
        if (status->f02 != 4) {
            goto reset0;
        }
        if (getTaskStatus(2) == 0) {
            goto success4;
        }
    fail:
        status->f03 = 0xE;
        goto end724;
    success4:
        gSpriteTexPage = 0xA17;
        loadTimImage((void *)0x801A0000);
        *(s16 *)&status->f5C = -0x106;
        status->f02 = 5;
        goto reset;
    reset0:
        status->f02 = 0;
    reset:
        status->f03 = 0;
        status->f29 = 0;
        status->f28 = 2;
        goto end724;
    less4:
        if (status->f02 == 4) {
            status->f5C = status->f5C + gFileViewerSlideOffsets[step & 0xFF];
        } else {
            status->f5C = status->f5C + *(u8 *)((u8 *)D_800A9CA3 - (step & 0xFF));
        }
    end724:
        drawFileViewer();
        return;
    case 6:
        if ((gItemUseFlags & 0x80) != 0) {
            return;
        }
        spuCtrl = g_pAotData;
        spuCtrl[0] = 0;
        spuSeq = spuCtrl + ((spuCtrl[1] & 0x80) != 0 ? 0x14 : 0xC);
        a0p = gStageNo;
        *(u16 *)(globalWork + 0x860A) = *(u16 *)spuSeq;
        if (*(s16 *)a0p >= 4) {
            setBitFlag((s32)(a0p + 0xC0), *(u16 *)(spuSeq + 4));
        } else {
            setBitFlag((s32)(a0p + 0xA0), *(u16 *)(spuSeq + 4));
        }
        voiceIndex = spuSeq[6];
        if (voiceIndex != 0xFF) {
            a0p = globalWork + (voiceIndex * 504) + 0x413C;
            *(s32 *)a0p = 0;
        }
        voiceFlags = spuSeq[7];
        if ((voiceFlags & 0x80) != 0) {
            espKillWorkById(5, ((voiceFlags & 0x60) >> 2) | 7, D_800D0300 + voiceIndex * 504);
        }
        soundEffect(0x4050000, 0);
        status->f01 = 0;
        return;
    default:
        return;
    }
}
