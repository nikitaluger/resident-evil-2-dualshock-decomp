unsigned int biosA0Printf();
extern s32 strMdecDmaStatus;
extern s32 strMdecFifoStatus;
extern s32 strMdecTimeout;
extern s32 *pMdecInDmaMadr;
extern u32 *pMdecInDmaChcr;
extern s32 *pMdecOutDmaMadr;
extern u32 *pMdecOutDmaChcr;
extern u32 *pMdecCtrl;
/**
 * MDEC DMA sync timeout handler: prints the timeout header for the named operation plus the
 * MDEC-in/out DMA and MDEC status registers, then resets the MDEC control register and stops both MDEC
 * DMA channels. Always returns 0.
 */
s32 mdecSyncTimeout(u32 opName)
{
  u32 mdecStatus;
  u32 dmaInChcr;
  u32 dmaOutChcr;
  s32 ret;
  biosA0Printf(&strMdecTimeout, opName);
  mdecStatus = *((volatile u32 *) pMdecCtrl);
  dmaInChcr = *((volatile u32 *) pMdecInDmaChcr);
  dmaOutChcr = *((volatile u32 *) pMdecOutDmaChcr);
  biosA0Printf(&strMdecDmaStatus, (dmaInChcr >> 0x18) & 1, (dmaOutChcr >> 0x18) & 1, *pMdecInDmaMadr, *pMdecOutDmaMadr);
  biosA0Printf(&strMdecFifoStatus, ((u32) (~mdecStatus)) >> 0x1F, (mdecStatus >> 0x1E) & 1, (mdecStatus >> 0x1D) & 1, (mdecStatus >> 0x1C) & 1, (mdecStatus >> 0x1B) & 1, (mdecStatus >> 0x19) & 1, (mdecStatus >> 0x17) & 1);
  *pMdecCtrl = 0x80000000;
  *pMdecInDmaChcr = 0;
  *pMdecOutDmaChcr = 0;
  ret = 0;
  *((volatile u32 *) pMdecOutDmaChcr);
  *pMdecCtrl = 0x60000000;
  return ret;
}

