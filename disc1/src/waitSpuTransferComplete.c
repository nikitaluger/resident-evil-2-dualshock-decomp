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

s32 waitSpuTransferStatus(void) {
    s32 count = 0x3D08F;
    do {
        if (spuTransferStatus(gSpuTransferStatus0) != 0) return 0;
        if (spuTransferStatus(gSpuTransferStatus1) != 0) return 1;
        count--;
        if (spuTransferStatus(gSpuTransferStatus2) != 0) return 2;
    } while (count != 0);
    return 3;
}

/**
 * Polls four SPU transfer channels (0x3D08F iterations max) and returns the index of the first one
 * whose transfer has completed; returns 3 if the fourth completes or the poll times out.
 */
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
