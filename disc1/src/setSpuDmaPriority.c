/**
 * Sets the priority of the SPU DMA channel in the DMA control register: clears the channel's priority
 * field, then programs 3 when priority is nonzero or 5 when it is zero.
 */
void setSpuDmaPriority(s32 priority) {
    *gSpuDmaCtrl &= 0xFFF8FFFF;
    if (priority != 0) {
        *gSpuDmaCtrl |= 0x30000;
    } else {
        *gSpuDmaCtrl |= 0x50000;
    }
}
