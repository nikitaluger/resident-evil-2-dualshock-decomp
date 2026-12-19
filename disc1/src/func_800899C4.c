extern s32 D_800DBB90;
extern s32 D_800EA22C;
extern s32 D_800EA230;
extern s32 D_800EAD9C;
extern s32 D_800C3D70;
extern s32 D_800C3D74;
extern void (*D_800D5218)(void);

struct U32S {
    s32 w;
} __attribute__((packed));

void func_800899C4(void) {
    u8 *entry;

    entry = (u8 *)D_800EAD9C + (D_800EA230 << 5);
    *(s16 *)entry = 2;
    *(struct U32S *)&D_800C3D70 = *(struct U32S *)(entry + 0x1C);
    D_800C3D74 = *(s32 *)(entry + 8);
    D_800EA230 = D_800EA22C;
    if (D_800D5218 != NULL) {
        D_800D5218();
    }
    D_800DBB90 = 0;
}
