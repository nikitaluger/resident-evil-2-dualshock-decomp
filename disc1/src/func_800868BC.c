extern volatile s32 *pDmaIrqControl;
extern s32 dmaChannelHandlers;
extern void func_800860B4(s32, void *);
extern void func_80086B38(s32 *, s32);
extern void func_80086A90(void);
extern void dmaInterruptHandler(void);

void *func_800868BC(void) {
    func_80086B38(&dmaChannelHandlers, 8);
    *pDmaIrqControl = 0;
    func_800860B4(3, dmaInterruptHandler);
    return func_80086A90;
}
