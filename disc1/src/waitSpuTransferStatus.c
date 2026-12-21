/* batch */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

s32 spuTransferStatus(s32);
extern s32 gSpuTransferStatus0;
extern s32 gSpuTransferStatus1;
extern s32 gSpuTransferStatus2;
extern s32 gSpuTransferCh0;
extern s32 gSpuTransferCh1;
extern s32 gSpuTransferCh2;
extern s32 gSpuTransferCh3;

/* Polls three SPU transfer status flags in a loop; returns the index of the first flag that becomes nonzero (0/1/2), or 3 after the iteration budget expires */ s32 waitSpuTransferStatus(void) {
    s32 count = 0x3D08F;
    for (; count != 0; count--) {
        if (spuTransferStatus(gSpuTransferStatus0) != 0) return 0;
        if (spuTransferStatus(gSpuTransferStatus1) != 0) return 1;
        if (spuTransferStatus(gSpuTransferStatus2) != 0) return 2;
    }
    return 3;
}

s32 waitSpuTransferComplete(void) {
    s32 count = 0x3D08F;
    do {
        if (spuTransferStatus(gSpuTransferCh0) != 0) return 0;
        if (spuTransferStatus(gSpuTransferCh1) != 0) return 1;
        if (spuTransferStatus(gSpuTransferCh2) != 0) return 2;
        if (spuTransferStatus(gSpuTransferCh3) != 0) return 3;
        count--;
    } while (count != 0);
    return 3;
}
