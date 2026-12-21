extern s32 *spuRegs;
extern s32 D_800AB240;
extern s32 gSpuAddrShift;
extern u32 D_800AB248;
extern s32 D_800AB24C;
/**
 * Converts a byte address to an SPU transfer address: when transfers need word alignment it rounds the
 * address up and masks it, then shifts it into SPU address units. regIndex >= 0 writes that unit to
 * the matching SPU register, -1 returns the low 16 bits of it, and -2 returns the aligned byte
 * address; the aligned address is returned in every case except -1.
 */
u32 spuSetTransferAddress(s32 regIndex, u32 addrIn) {
    u32 addr;
    u32 spuAddr;
    addr = addrIn;
    if ((D_800AB240 != 0) && ((addr % D_800AB248) != 0)) {
        addr += D_800AB248;
        addr &= ~D_800AB24C;
    }
    spuAddr = addr >> gSpuAddrShift;
    if (regIndex != -2) {
        if (regIndex == -1) {
            return spuAddr & 0xFFFF;
        }
        goto repair_exit;
    }
    return addr;
repair_exit:
    *(u16 *)((regIndex * 2) + (u32)spuRegs) = spuAddr;
    return addr;
}
