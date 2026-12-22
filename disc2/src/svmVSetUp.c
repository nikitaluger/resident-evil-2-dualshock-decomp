/* identical to func_80084DA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSvmVabProgramAttrs[];
extern s32 gVabHeaderTable[];
extern s32 gVabToneTable[];
extern s16 g_svmMaxPrograms;
extern s32 g_svmPg;
extern s32 g_svmVh;
extern s32 g_svmTn;
extern s8 D_800DCBE9;
extern s8 D_800DCBEE;
extern s8 g_svmToneBase;
extern u8 gVabLoadState[];

/* SVM voice setup: selects a VAB program (0-15) and tone, verifies the program bank is loaded and the tone is in range, then stores the current program/tone and the tone attribute base pointer plus Vh/Tn parameters into the SVM voice globals. Returns 0 on success, -1 when the program is not loaded or the tone is out of range. */ s32 svmVSetUp(s32 program, s16 tone) {
    s32 vh;
    s32 pg;
    s32 tn;
    s8 savedProgram;
    s8 savedTone;

    savedProgram = program;
    savedTone = tone;
    if ((u32)(program & 0xFFFF) < 0x10) {
        program = (s16)program;
        if (gVabLoadState[program] != 1) {
            return -1;
        }
        if ((s16)tone < g_svmMaxPrograms) {
            goto repair_exit;
        }
    }
    return -1;
repair_exit:
    vh = gVabHeaderTable[program];
            pg = gSvmVabProgramAttrs[program];
            D_800DCBE9 = savedProgram;
            tn = gVabToneTable[program];
            (&g_svmToneBase)[-1] = savedTone;
            g_svmToneBase = *(s32 *)(((s16)tone << 4) + pg + 8);
            g_svmVh = vh;
            g_svmPg = pg;
            g_svmTn = tn;
            return 0;
}
