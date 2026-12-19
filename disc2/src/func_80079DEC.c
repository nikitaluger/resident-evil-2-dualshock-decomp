/* identical to func_80079E34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
M2C_UNK func_80084064(s16, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_80084694(s16);
extern s32 D_800DCB8C;
extern s32 D_800EA208[];
extern s16 D_800EAD30;

typedef struct CellStruct {
    u8 pad0[0x22];
    u8 f22;
    s8 f23;
    u8 pad24[0x24];
    s16 f48;
    s16 f4A;
    s16 f4C;
    s16 f4E;
    u8 pad50[8];
    s16 f58;
    s16 f5A;
    s16 f5C;
    s16 f5E;
    u8 pad60[0x38];
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
} CellStruct;

void func_80079DEC(s16 arg0) {
    s32 i;
    func_80084064(arg0, 0, 0, 1);
    func_80084694(arg0);
    D_800DCB8C &= ~(1 << arg0);
    for (i = 0; i < D_800EAD30; i++) {
        ((CellStruct *)D_800EA208[arg0])[i].f98 = 0;
        ((CellStruct *)D_800EA208[arg0])[i].f22 = 0xFF;
        ((CellStruct *)D_800EA208[arg0])[i].f23 = 0;
        ((CellStruct *)D_800EA208[arg0])[i].f48 = 0;
        ((CellStruct *)D_800EA208[arg0])[i].f4A = 0;
        ((CellStruct *)D_800EA208[arg0])[i].f9C = 0;
        ((CellStruct *)D_800EA208[arg0])[i].fA0 = 0;
        ((CellStruct *)D_800EA208[arg0])[i].f4C = 0;
        ((CellStruct *)D_800EA208[arg0])[i].fAC = 0;
        ((CellStruct *)D_800EA208[arg0])[i].fA8 = 0;
        ((CellStruct *)D_800EA208[arg0])[i].fA4 = 0;
        ((CellStruct *)D_800EA208[arg0])[i].f4E = 0;
        ((CellStruct *)D_800EA208[arg0])[i].f58 = 0x7F;
        ((CellStruct *)D_800EA208[arg0])[i].f5A = 0x7F;
    }
}
