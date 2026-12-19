extern u8 D_800CFC02[];
extern u8 *pRoom;
extern u8 gRoomObjects[];

void func_80052E7C(void) {
    s8 *pEw;
    s32 **ppEm;
    s8 *pOm;
    s8 *pOm2;

    *(u16 *)D_800CFC02 = 0xFFFF;
    for (ppEm = (s32 **)(D_800CFC02 + 0x21A); ppEm != *(s32 **)(D_800CFC02 - 0x18CE); ppEm++) {
        pEw = *(s8 **)ppEm;
        if ((*(s32 *)pEw & 1) != 0) {
            *(u16 *)(pEw + 0xA) = 0xFFFF;
        }
    }
    pOm = gRoomObjects;
    pOm2 = pOm + *(u8 *)(pRoom + 2) * 0x1F8;
    for (; pOm < pOm2; pOm += 0x1F8) {
        if ((*(s32 *)pOm & 1) != 0) {
            *(u16 *)(pOm + 0xA) = 0xFFFF;
        }
    }
}
