/* identical to func_80094B38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *g_mdecInChcr;
extern volatile s32 *g_mdecOutChcr;
extern volatile s32 *gMdecCtrl;
extern s32 g_mdecWork0;
extern s32 g_mdecWork1;
extern s32 g_mdecRestErrMsg;
void mdecDmaSend(s32 *arg0, u32 arg1);
s32 biosPrintf(s32 *arg0, s32 arg1);

/* Resets or initialises the MDEC decoder: mode 0 clears the channels and DMA-loads two 32-byte work buffers; mode 1 resets and restarts the channels; any other mode prints an error. */ void mdecReset(s32 arg0) {
    switch (arg0) {
        case 0: {
            s32 *p;
            u32 n;
            *gMdecCtrl = 0x80000000;
            *g_mdecInChcr = 0;
            p = &g_mdecWork0;
            *g_mdecOutChcr = 0;
            n = 0x20;
            *gMdecCtrl = 0x60000000;
            mdecDmaSend(p, n);
            mdecDmaSend(&g_mdecWork1, 0x20U);
        }
            return;
        case 1: {
            s32 temp;

            *gMdecCtrl = 0x80000000;
            *g_mdecInChcr = 0;
            *g_mdecOutChcr = 0;
            temp = *g_mdecOutChcr;
            *gMdecCtrl = 0x60000000;
            return;
        }
    }
    biosPrintf(&g_mdecRestErrMsg, arg0);
}
