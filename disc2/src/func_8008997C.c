/* identical to func_800899C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800DBB48;
extern s32 D_800EA1E4;
extern s32 D_800EA1E8;
extern s32 D_800EAD54;
extern s32 D_800C3D28;
extern s32 D_800C3D2C;
extern void (*D_800D51D0)(void);

struct U32S {
    s32 w;
} __attribute__((packed));

void func_8008997C(void) {
    u8 *entry;

    entry = (u8 *)D_800EAD54 + (D_800EA1E8 << 5);
    *(s16 *)entry = 2;
    *(struct U32S *)&D_800C3D28 = *(struct U32S *)(entry + 0x1C);
    D_800C3D2C = *(s32 *)(entry + 8);
    D_800EA1E8 = D_800EA1E4;
    if (D_800D51D0 != NULL) {
        D_800D51D0();
    }
    D_800DBB48 = 0;
}
