/* identical to func_801C3CB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* batch */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

s32 func_800956CC(s32);
extern s32 D_800D8C8C;
extern s32 D_800D8C94;
extern s32 D_800D8C98;
extern s32 D_800D7698;
extern s32 D_800D7828;
extern s32 D_800D782C;
extern s32 D_800D7830;

s32 func_801C3CB8(void) {
    s32 count = 0x3D08F;
    for (; count != 0; count--) {
        if (func_800956CC(D_800D8C8C) != 0) return 0;
        if (func_800956CC(D_800D8C94) != 0) return 1;
        if (func_800956CC(D_800D8C98) != 0) return 2;
    }
    return 3;
}

s32 func_801C3C1C(void) {
    s32 count = 0x3D08F;
    do {
        if (func_800956CC(D_800D7698) != 0) return 0;
        if (func_800956CC(D_800D7828) != 0) return 1;
        if (func_800956CC(D_800D782C) != 0) return 2;
        if (func_800956CC(D_800D7830) != 0) return 3;
        count--;
    } while (count != 0);
    return 3;
}
