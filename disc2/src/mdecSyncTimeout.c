/* identical to func_80094EA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
unsigned int biosPrintf();
extern s32 mdecDmaStatusFmt;
extern s32 mdecFifoStatusFmt;
extern s32 mdecTimeoutFmt;
extern s32 *g_mdecInMadr;
extern u32 *g_mdecInChcr;
extern s32 *g_mdecOutMadrReg;
extern u32 *g_mdecOutChcr;
extern u32 *gMdecCtrl;
/**
 * MDEC synchronisation timeout handler: prints the MDEC DMA and FIFO status, then resets the MDEC and
 * its input/output DMA channels and re-enables DMA, reading the control register back to flush the
 * writes. The argument is the caller's name shown in the timeout message.
 */
s32 mdecSyncTimeout(u32 name)
{
  u32 mdecCtrl;
  u32 dmaInChcr;
  u32 dmaOutChcr;
  s32 ret;
  biosPrintf(&mdecTimeoutFmt, name);
  mdecCtrl = *((volatile u32 *) gMdecCtrl);
  dmaInChcr = *((volatile u32 *) g_mdecInChcr);
  dmaOutChcr = *((volatile u32 *) g_mdecOutChcr);
  biosPrintf(&mdecDmaStatusFmt, (dmaInChcr >> 0x18) & 1, (dmaOutChcr >> 0x18) & 1, *g_mdecInMadr, *g_mdecOutMadrReg);
  biosPrintf(&mdecFifoStatusFmt, ((u32) (~mdecCtrl)) >> 0x1F, (mdecCtrl >> 0x1E) & 1, (mdecCtrl >> 0x1D) & 1, (mdecCtrl >> 0x1C) & 1, (mdecCtrl >> 0x1B) & 1, (mdecCtrl >> 0x19) & 1, (mdecCtrl >> 0x17) & 1);
  *gMdecCtrl = 0x80000000;
  *g_mdecInChcr = 0;
  *g_mdecOutChcr = 0;
  ret = 0;
  *((volatile u32 *) g_mdecOutChcr);
  *gMdecCtrl = 0x60000000;
  return ret;
}

