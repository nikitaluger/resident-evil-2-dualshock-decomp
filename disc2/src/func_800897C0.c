/* identical to func_80089808 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char u_char;
typedef struct { s32 madr; s32 bcr; s32 chcr; s32 unk; } DMA_CONTROL;
extern volatile u8 *D_800AD108;
extern volatile s32 *D_800AD120;
extern volatile u8 *D_800AD124;
extern char D_80012214[];
extern s32 func_8009884C(char *arg0, ...);
#define D_800B5490 D_800AD108
#define D_800B54A8 D_800AD120
#define D_800B54AC D_800AD124
#define printf func_8009884C
void func_800897C0(s32 id, void* addr, u32 blocks, u32 size, u32 control, u_char arg5, u32 arg6) {
    s32 i;
    s32 temp;
    s32 temp2;
    u8 v;
    volatile s32 ret;
    volatile s32* ptr;

    for (i = 0; *(volatile u32*)(0x1F801088 + (id << 4)) & 0x01000000; i++) {
        if (i == 0x10000) {
            printf(D_80012214,
                   *(volatile u32*)(0x1F801088 + (id << 4)));
            break;
        }
    }
    if (arg5 == 1) {
        u8* q = (u8*)D_800B54AC;
        v = q[2];
        v |= 1 << id;
        q[2] = v;
    } else {
        u8* q = (u8*)D_800B54AC;
        v = q[2];
        v &= ~(1 << id);
        q[2] = v;
    }
    do {
        ret = *(volatile s32*)D_800B54AC;
    } while (0);
    temp2 = id << 2;
    temp2 = temp2 + 3;
    temp = 1;
    temp = temp << temp2;
    ptr = &((volatile DMA_CONTROL*)0x1F801080)[id].madr;
    temp2 = *D_800B54A8;
    temp2 |= temp;
    *D_800B54A8 = temp2;
    *ptr++ = (s32)addr;
    *ptr++ = (blocks << 16) | size;
    while (!(*D_800B5490 & 0x40)) {
    }
    *ptr = control;
    do {
        ret = *ptr;
    } while (0);
}
