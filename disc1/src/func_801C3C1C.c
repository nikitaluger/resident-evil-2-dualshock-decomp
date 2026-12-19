/* batch */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

s32 func_80095714(s32);
extern s32 D_800D8CD4;
extern s32 D_800D8CDC;
extern s32 D_800D8CE0;
extern s32 D_800D7698;
extern s32 D_800D7828;
extern s32 D_800D782C;
extern s32 D_800D7830;

s32 func_801C3CB4(void) {
    s32 count = 0x3D08F;
    do {
        if (func_80095714(D_800D8CD4) != 0) return 0;
        if (func_80095714(D_800D8CDC) != 0) return 1;
        count--;
        if (func_80095714(D_800D8CE0) != 0) return 2;
    } while (count != 0);
    return 3;
}

s32 func_801C3C1C(void) {
    s32 count = 0x3D08F;
    do {
        if (func_80095714(D_800D7698) != 0) return 0;
        if (func_80095714(D_800D7828) != 0) return 1;
        if (func_80095714(D_800D782C) != 0) return 2;
        if (func_80095714(D_800D7830) != 0) return 3;
        count--;
    } while (count != 0);
    return 3;
}
