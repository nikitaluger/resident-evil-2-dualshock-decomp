/* identical to func_800883A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 *D_800AD070;
extern s8 *D_800AD078;
extern u8 *D_800AD07C;
extern volatile s32 *D_800AD080;
extern volatile s8 D_800AD088[];
extern volatile u8 D_800AD089;
extern u8 D_800AD08A;

void func_8008835C(void) {
    *D_800AD070 = 1;
    if (*D_800AD07C & 7) {
        do {
            *D_800AD070 = 1;
            *D_800AD07C = 7;
            *D_800AD078 = 7;
        } while (*D_800AD07C & 7);
    }
    *(volatile u8 *)&D_800AD08A = 0;
    D_800AD089 = *(volatile u8 *)&D_800AD08A;
    D_800AD088[0] = 2;
    *D_800AD070 = 0;
    *D_800AD07C = 0;
    *D_800AD080 = 0x1325;
}
